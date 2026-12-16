// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectcondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectConditionByConditionNo returns every emea project condition matching the condition no.
func (s *Store) FindEmeaProjectConditionByConditionNo(ctx context.Context, conditionNo string) ([]EmeaProjectCondition, error) {
	const q = `SELECT condition_no, project_ref, voyage_ref, insured_name, sum_insured, gross_weight_kg
		FROM qnm.emea_project_condition WHERE condition_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCondition
	for rows.Next() {
		var r EmeaProjectCondition
		if err := rows.Scan(&r.ConditionNo, &r.ProjectRef, &r.VoyageRef, &r.InsuredName, &r.SumInsured, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectConditionWithinTolerance flags emea project condition once the treaty year rolls over.
func IsEmeaProjectConditionWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaProjectConditionByGrossWeightKg returns every emea project condition matching the gross weight kg.
func (s *Store) FindEmeaProjectConditionByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaProjectCondition, error) {
	const q = `SELECT condition_no, project_ref, voyage_ref, insured_name, sum_insured, gross_weight_kg
		FROM qnm.emea_project_condition WHERE gross_weight_kg = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectConditionByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCondition
	for rows.Next() {
		var r EmeaProjectCondition
		if err := rows.Scan(&r.ConditionNo, &r.ProjectRef, &r.VoyageRef, &r.InsuredName, &r.SumInsured, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectConditionByInsuredName returns every emea project condition matching the insured name.
func (s *Store) FindEmeaProjectConditionByInsuredName(ctx context.Context, insuredName string) ([]EmeaProjectCondition, error) {
	const q = `SELECT condition_no, project_ref, voyage_ref, insured_name, sum_insured, gross_weight_kg
		FROM qnm.emea_project_condition WHERE insured_name = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectConditionByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCondition
	for rows.Next() {
		var r EmeaProjectCondition
		if err := rows.Scan(&r.ConditionNo, &r.ProjectRef, &r.VoyageRef, &r.InsuredName, &r.SumInsured, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectConditionByCargoClass returns every emea project condition matching the cargo class.
func (s *Store) FindEmeaProjectConditionByCargoClass(ctx context.Context, cargoClass string) ([]EmeaProjectCondition, error) {
	const q = `SELECT condition_no, project_ref, voyage_ref, insured_name, sum_insured, gross_weight_kg
		FROM qnm.emea_project_condition WHERE cargo_class = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectConditionByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectCondition
	for rows.Next() {
		var r EmeaProjectCondition
		if err := rows.Scan(&r.ConditionNo, &r.ProjectRef, &r.VoyageRef, &r.InsuredName, &r.SumInsured, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

