// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transittariff

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads transit tariff data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitTariffByTariffNo returns every transit tariff matching the tariff no.
func (s *Store) FindTransitTariffByTariffNo(ctx context.Context, tariffNo string) ([]TransitTariff, error) {
	const q = `SELECT tariff_no, transit_ref, approved_flag, country_code, expiry_date, line_count
		FROM qnm.transit_tariff WHERE tariff_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, tariffNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitTariffByTariffNo: %w", err)
	}
	defer rows.Close()
	var out []TransitTariff
	for rows.Next() {
		var r TransitTariff
		if err := rows.Scan(&r.TariffNo, &r.TransitRef, &r.ApprovedFlag, &r.CountryCode, &r.ExpiryDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitTariffByPriority returns every transit tariff matching the priority.
func (s *Store) FindTransitTariffByPriority(ctx context.Context, priority int) ([]TransitTariff, error) {
	const q = `SELECT tariff_no, transit_ref, approved_flag, country_code, expiry_date, line_count
		FROM qnm.transit_tariff WHERE priority = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindTransitTariffByPriority: %w", err)
	}
	defer rows.Close()
	var out []TransitTariff
	for rows.Next() {
		var r TransitTariff
		if err := rows.Scan(&r.TariffNo, &r.TransitRef, &r.ApprovedFlag, &r.CountryCode, &r.ExpiryDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitTariffByLineCount returns every transit tariff matching the line count.
func (s *Store) FindTransitTariffByLineCount(ctx context.Context, lineCount int) ([]TransitTariff, error) {
	const q = `SELECT tariff_no, transit_ref, approved_flag, country_code, expiry_date, line_count
		FROM qnm.transit_tariff WHERE line_count = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitTariffByLineCount: %w", err)
	}
	defer rows.Close()
	var out []TransitTariff
	for rows.Next() {
		var r TransitTariff
		if err := rows.Scan(&r.TariffNo, &r.TransitRef, &r.ApprovedFlag, &r.CountryCode, &r.ExpiryDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitTariffByLineCount2 returns every transit tariff matching the line count.
func (s *Store) FindTransitTariffByLineCount2(ctx context.Context, lineCount int) ([]TransitTariff, error) {
	const q = `SELECT tariff_no, transit_ref, approved_flag, country_code, expiry_date, line_count
		FROM qnm.transit_tariff WHERE line_count = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitTariffByLineCount2: %w", err)
	}
	defer rows.Close()
	var out []TransitTariff
	for rows.Next() {
		var r TransitTariff
		if err := rows.Scan(&r.TariffNo, &r.TransitRef, &r.ApprovedFlag, &r.CountryCode, &r.ExpiryDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitTariffByApprovedFlag returns every transit tariff matching the approved flag.
func (s *Store) FindTransitTariffByApprovedFlag(ctx context.Context, approvedFlag bool) ([]TransitTariff, error) {
	const q = `SELECT tariff_no, transit_ref, approved_flag, country_code, expiry_date, line_count
		FROM qnm.transit_tariff WHERE approved_flag = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindTransitTariffByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []TransitTariff
	for rows.Next() {
		var r TransitTariff
		if err := rows.Scan(&r.TariffNo, &r.TransitRef, &r.ApprovedFlag, &r.CountryCode, &r.ExpiryDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

