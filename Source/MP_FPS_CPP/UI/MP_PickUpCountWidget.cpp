// Fill out your copyright notice in the Description page of Project Settings.


#include "MP_PickUpCountWidget.h"

void UMP_PickUpCountWidget::SetPickUpCount(int32 NewPickUpCount) const
{
	Text_PickUpCount->SetText(FText::AsNumber(NewPickUpCount));
}
