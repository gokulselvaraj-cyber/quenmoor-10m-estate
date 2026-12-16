// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorecondition

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads offshore condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreConditionByConditionNo returns every offshore condition matching the condition no.
func (s *Store) FindOffshoreConditionByConditionNo(ctx context.Context, conditionNo string) ([]OffshoreCondition, error) {
	const q = `SELECT condition_no, offshore_ref, surveyor_ref, created_by, port_of_discharge, reserve_amount
		FROM qnm.offshore_condition WHERE condition_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCondition
	for rows.Next() {
		var r OffshoreCondition
		if err := rows.Scan(&r.ConditionNo, &r.OffshoreRef, &r.SurveyorRef, &r.CreatedBy, &r.PortOfDischarge, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreConditionByCancelledFlag returns every offshore condition matching the cancelled flag.
func (s *Store) FindOffshoreConditionByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]OffshoreCondition, error) {
	const q = `SELECT condition_no, offshore_ref, surveyor_ref, created_by, port_of_discharge, reserve_amount
		FROM qnm.offshore_condition WHERE cancelled_flag = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreConditionByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCondition
	for rows.Next() {
		var r OffshoreCondition
		if err := rows.Scan(&r.ConditionNo, &r.OffshoreRef, &r.SurveyorRef, &r.CreatedBy, &r.PortOfDischarge, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreConditionByGrossAmount returns every offshore condition matching the gross amount.
func (s *Store) FindOffshoreConditionByGrossAmount(ctx context.Context, grossAmount float64) ([]OffshoreCondition, error) {
	const q = `SELECT condition_no, offshore_ref, surveyor_ref, created_by, port_of_discharge, reserve_amount
		FROM qnm.offshore_condition WHERE gross_amount = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreConditionByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCondition
	for rows.Next() {
		var r OffshoreCondition
		if err := rows.Scan(&r.ConditionNo, &r.OffshoreRef, &r.SurveyorRef, &r.CreatedBy, &r.PortOfDischarge, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreConditionByConditionNo2 returns every offshore condition matching the condition no.
func (s *Store) FindOffshoreConditionByConditionNo2(ctx context.Context, conditionNo string) ([]OffshoreCondition, error) {
	const q = `SELECT condition_no, offshore_ref, surveyor_ref, created_by, port_of_discharge, reserve_amount
		FROM qnm.offshore_condition WHERE condition_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreConditionByConditionNo2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCondition
	for rows.Next() {
		var r OffshoreCondition
		if err := rows.Scan(&r.ConditionNo, &r.OffshoreRef, &r.SurveyorRef, &r.CreatedBy, &r.PortOfDischarge, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

