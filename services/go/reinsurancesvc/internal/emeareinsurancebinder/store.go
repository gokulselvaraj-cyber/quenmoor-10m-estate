// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancebinder

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea reinsurance binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceBinderByBinderNo returns every emea reinsurance binder matching the binder no.
func (s *Store) FindEmeaReinsuranceBinderByBinderNo(ctx context.Context, binderNo string) ([]EmeaReinsuranceBinder, error) {
	const q = `SELECT binder_no, reinsurance_ref, gross_weight_kg, surveyor_ref, broker_ref, quantity
		FROM qnm.emea_reinsurance_binder WHERE binder_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceBinder
	for rows.Next() {
		var r EmeaReinsuranceBinder
		if err := rows.Scan(&r.BinderNo, &r.ReinsuranceRef, &r.GrossWeightKg, &r.SurveyorRef, &r.BrokerRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceBinderByPriority returns every emea reinsurance binder matching the priority.
func (s *Store) FindEmeaReinsuranceBinderByPriority(ctx context.Context, priority int) ([]EmeaReinsuranceBinder, error) {
	const q = `SELECT binder_no, reinsurance_ref, gross_weight_kg, surveyor_ref, broker_ref, quantity
		FROM qnm.emea_reinsurance_binder WHERE priority = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceBinderByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceBinder
	for rows.Next() {
		var r EmeaReinsuranceBinder
		if err := rows.Scan(&r.BinderNo, &r.ReinsuranceRef, &r.GrossWeightKg, &r.SurveyorRef, &r.BrokerRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceBinderByPerilCode returns every emea reinsurance binder matching the peril code.
func (s *Store) FindEmeaReinsuranceBinderByPerilCode(ctx context.Context, perilCode string) ([]EmeaReinsuranceBinder, error) {
	const q = `SELECT binder_no, reinsurance_ref, gross_weight_kg, surveyor_ref, broker_ref, quantity
		FROM qnm.emea_reinsurance_binder WHERE peril_code = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceBinderByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceBinder
	for rows.Next() {
		var r EmeaReinsuranceBinder
		if err := rows.Scan(&r.BinderNo, &r.ReinsuranceRef, &r.GrossWeightKg, &r.SurveyorRef, &r.BrokerRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

