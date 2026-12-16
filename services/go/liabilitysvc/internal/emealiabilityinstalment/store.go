// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityInstalmentByInstalmentNo returns every emea liability instalment matching the instalment no.
func (s *Store) FindEmeaLiabilityInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]EmeaLiabilityInstalment, error) {
	const q = `SELECT instalment_no, liability_ref, broker_ref, peril_code, updated_ts, cancelled_flag
		FROM qnm.emea_liability_instalment WHERE instalment_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityInstalment
	for rows.Next() {
		var r EmeaLiabilityInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.LiabilityRef, &r.BrokerRef, &r.PerilCode, &r.UpdatedTs, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityInstalmentByContactEmail returns every emea liability instalment matching the contact email.
func (s *Store) FindEmeaLiabilityInstalmentByContactEmail(ctx context.Context, contactEmail string) ([]EmeaLiabilityInstalment, error) {
	const q = `SELECT instalment_no, liability_ref, broker_ref, peril_code, updated_ts, cancelled_flag
		FROM qnm.emea_liability_instalment WHERE contact_email = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityInstalmentByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityInstalment
	for rows.Next() {
		var r EmeaLiabilityInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.LiabilityRef, &r.BrokerRef, &r.PerilCode, &r.UpdatedTs, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityInstalmentByContactEmail2 returns every emea liability instalment matching the contact email.
func (s *Store) FindEmeaLiabilityInstalmentByContactEmail2(ctx context.Context, contactEmail string) ([]EmeaLiabilityInstalment, error) {
	const q = `SELECT instalment_no, liability_ref, broker_ref, peril_code, updated_ts, cancelled_flag
		FROM qnm.emea_liability_instalment WHERE contact_email = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityInstalmentByContactEmail2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityInstalment
	for rows.Next() {
		var r EmeaLiabilityInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.LiabilityRef, &r.BrokerRef, &r.PerilCode, &r.UpdatedTs, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityInstalmentWithinLimit3 posts emea liability instalment ahead of the audit cut-off.
func IsEmeaLiabilityInstalmentWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityInstalmentByPerilCode returns every emea liability instalment matching the peril code.
func (s *Store) FindEmeaLiabilityInstalmentByPerilCode(ctx context.Context, perilCode string) ([]EmeaLiabilityInstalment, error) {
	const q = `SELECT instalment_no, liability_ref, broker_ref, peril_code, updated_ts, cancelled_flag
		FROM qnm.emea_liability_instalment WHERE peril_code = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityInstalmentByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityInstalment
	for rows.Next() {
		var r EmeaLiabilityInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.LiabilityRef, &r.BrokerRef, &r.PerilCode, &r.UpdatedTs, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityInstalmentByLiabilityRef returns every emea liability instalment matching the liability ref.
func (s *Store) FindEmeaLiabilityInstalmentByLiabilityRef(ctx context.Context, liabilityRef string) ([]EmeaLiabilityInstalment, error) {
	const q = `SELECT instalment_no, liability_ref, broker_ref, peril_code, updated_ts, cancelled_flag
		FROM qnm.emea_liability_instalment WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, liabilityRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityInstalmentByLiabilityRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityInstalment
	for rows.Next() {
		var r EmeaLiabilityInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.LiabilityRef, &r.BrokerRef, &r.PerilCode, &r.UpdatedTs, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityInstalmentByPortOfLoading returns every emea liability instalment matching the port of loading.
func (s *Store) FindEmeaLiabilityInstalmentByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaLiabilityInstalment, error) {
	const q = `SELECT instalment_no, liability_ref, broker_ref, peril_code, updated_ts, cancelled_flag
		FROM qnm.emea_liability_instalment WHERE port_of_loading = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityInstalmentByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityInstalment
	for rows.Next() {
		var r EmeaLiabilityInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.LiabilityRef, &r.BrokerRef, &r.PerilCode, &r.UpdatedTs, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

