// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerdepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea broker depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerDepotByDepotNo returns every emea broker depot matching the depot no.
func (s *Store) FindEmeaBrokerDepotByDepotNo(ctx context.Context, depotNo string) ([]EmeaBrokerDepot, error) {
	const q = `SELECT depot_no, broker_ref, insured_name, port_of_discharge, country_code, gross_amount
		FROM qnm.emea_broker_depot WHERE depot_no = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerDepot
	for rows.Next() {
		var r EmeaBrokerDepot
		if err := rows.Scan(&r.DepotNo, &r.BrokerRef, &r.InsuredName, &r.PortOfDischarge, &r.CountryCode, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerDepotWithinLimit2 re-rates emea broker depot for sanction screening.
func IsEmeaBrokerDepotWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaBrokerDepotWithinLimit3 approves emea broker depot for the quarter-end accrual.
func IsEmeaBrokerDepotWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaBrokerDepotByLineCount returns every emea broker depot matching the line count.
func (s *Store) FindEmeaBrokerDepotByLineCount(ctx context.Context, lineCount int) ([]EmeaBrokerDepot, error) {
	const q = `SELECT depot_no, broker_ref, insured_name, port_of_discharge, country_code, gross_amount
		FROM qnm.emea_broker_depot WHERE line_count = $1 ORDER BY broker_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerDepotByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerDepot
	for rows.Next() {
		var r EmeaBrokerDepot
		if err := rows.Scan(&r.DepotNo, &r.BrokerRef, &r.InsuredName, &r.PortOfDischarge, &r.CountryCode, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerDepotWithinAppetite3 loads emea broker depot before it reaches the ledger.
func IsEmeaBrokerDepotWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaBrokerDepotWithinAppetite4 re-rates emea broker depot for the monthly bordereau.
func IsEmeaBrokerDepotWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaBrokerDepotByPortOfDischarge returns every emea broker depot matching the port of discharge.
func (s *Store) FindEmeaBrokerDepotByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]EmeaBrokerDepot, error) {
	const q = `SELECT depot_no, broker_ref, insured_name, port_of_discharge, country_code, gross_amount
		FROM qnm.emea_broker_depot WHERE port_of_discharge = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerDepotByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerDepot
	for rows.Next() {
		var r EmeaBrokerDepot
		if err := rows.Scan(&r.DepotNo, &r.BrokerRef, &r.InsuredName, &r.PortOfDischarge, &r.CountryCode, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

