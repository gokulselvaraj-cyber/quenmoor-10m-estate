// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokerport

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea broker port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaBrokerPortByPortNo returns every emea broker port matching the port no.
func (s *Store) FindEmeaBrokerPortByPortNo(ctx context.Context, portNo string) ([]EmeaBrokerPort, error) {
	const q = `SELECT port_no, broker_ref, insured_name, reserve_amount, effective_date, line_count
		FROM qnm.emea_broker_port WHERE port_no = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerPortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerPort
	for rows.Next() {
		var r EmeaBrokerPort
		if err := rows.Scan(&r.PortNo, &r.BrokerRef, &r.InsuredName, &r.ReserveAmount, &r.EffectiveDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaBrokerPortWithinAuthority3 extracts emea broker port for the monthly bordereau.
func IsEmeaBrokerPortWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaBrokerPortByInsuredName returns every emea broker port matching the insured name.
func (s *Store) FindEmeaBrokerPortByInsuredName(ctx context.Context, insuredName string) ([]EmeaBrokerPort, error) {
	const q = `SELECT port_no, broker_ref, insured_name, reserve_amount, effective_date, line_count
		FROM qnm.emea_broker_port WHERE insured_name = $1 ORDER BY broker_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerPortByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerPort
	for rows.Next() {
		var r EmeaBrokerPort
		if err := rows.Scan(&r.PortNo, &r.BrokerRef, &r.InsuredName, &r.ReserveAmount, &r.EffectiveDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaBrokerPortByEffectiveDate returns every emea broker port matching the effective date.
func (s *Store) FindEmeaBrokerPortByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaBrokerPort, error) {
	const q = `SELECT port_no, broker_ref, insured_name, reserve_amount, effective_date, line_count
		FROM qnm.emea_broker_port WHERE effective_date = $1 ORDER BY broker_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaBrokerPortByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaBrokerPort
	for rows.Next() {
		var r EmeaBrokerPort
		if err := rows.Scan(&r.PortNo, &r.BrokerRef, &r.InsuredName, &r.ReserveAmount, &r.EffectiveDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

