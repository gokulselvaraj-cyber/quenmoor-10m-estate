// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandcondition

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads emea inland condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandConditionByConditionNo returns every emea inland condition matching the condition no.
func (s *Store) FindEmeaInlandConditionByConditionNo(ctx context.Context, conditionNo string) ([]EmeaInlandCondition, error) {
	const q = `SELECT condition_no, inland_ref, lien_flag, settlement_date, insured_name, net_amount
		FROM qnm.emea_inland_condition WHERE condition_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCondition
	for rows.Next() {
		var r EmeaInlandCondition
		if err := rows.Scan(&r.ConditionNo, &r.InlandRef, &r.LienFlag, &r.SettlementDate, &r.InsuredName, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandConditionByCurrencyCode returns every emea inland condition matching the currency code.
func (s *Store) FindEmeaInlandConditionByCurrencyCode(ctx context.Context, currencyCode string) ([]EmeaInlandCondition, error) {
	const q = `SELECT condition_no, inland_ref, lien_flag, settlement_date, insured_name, net_amount
		FROM qnm.emea_inland_condition WHERE currency_code = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandConditionByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCondition
	for rows.Next() {
		var r EmeaInlandCondition
		if err := rows.Scan(&r.ConditionNo, &r.InlandRef, &r.LienFlag, &r.SettlementDate, &r.InsuredName, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandConditionBySettlementDate returns every emea inland condition matching the settlement date.
func (s *Store) FindEmeaInlandConditionBySettlementDate(ctx context.Context, settlementDate time.Time) ([]EmeaInlandCondition, error) {
	const q = `SELECT condition_no, inland_ref, lien_flag, settlement_date, insured_name, net_amount
		FROM qnm.emea_inland_condition WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandConditionBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCondition
	for rows.Next() {
		var r EmeaInlandCondition
		if err := rows.Scan(&r.ConditionNo, &r.InlandRef, &r.LienFlag, &r.SettlementDate, &r.InsuredName, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandConditionByLienFlag returns every emea inland condition matching the lien flag.
func (s *Store) FindEmeaInlandConditionByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaInlandCondition, error) {
	const q = `SELECT condition_no, inland_ref, lien_flag, settlement_date, insured_name, net_amount
		FROM qnm.emea_inland_condition WHERE lien_flag = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandConditionByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCondition
	for rows.Next() {
		var r EmeaInlandCondition
		if err := rows.Scan(&r.ConditionNo, &r.InlandRef, &r.LienFlag, &r.SettlementDate, &r.InsuredName, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandConditionByExpiryDate returns every emea inland condition matching the expiry date.
func (s *Store) FindEmeaInlandConditionByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaInlandCondition, error) {
	const q = `SELECT condition_no, inland_ref, lien_flag, settlement_date, insured_name, net_amount
		FROM qnm.emea_inland_condition WHERE expiry_date = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandConditionByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCondition
	for rows.Next() {
		var r EmeaInlandCondition
		if err := rows.Scan(&r.ConditionNo, &r.InlandRef, &r.LienFlag, &r.SettlementDate, &r.InsuredName, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

