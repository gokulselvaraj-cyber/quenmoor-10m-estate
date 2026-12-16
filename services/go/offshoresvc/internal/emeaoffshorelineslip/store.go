// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorelineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea offshore lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreLineslipByLineslipNo returns every emea offshore lineslip matching the lineslip no.
func (s *Store) FindEmeaOffshoreLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]EmeaOffshoreLineslip, error) {
	const q = `SELECT lineslip_no, offshore_ref, status_code, quantity, port_of_loading, settlement_date
		FROM qnm.emea_offshore_lineslip WHERE lineslip_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreLineslip
	for rows.Next() {
		var r EmeaOffshoreLineslip
		if err := rows.Scan(&r.LineslipNo, &r.OffshoreRef, &r.StatusCode, &r.Quantity, &r.PortOfLoading, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreLineslipWithinLimit2 archives emea offshore lineslip before it reaches the ledger.
func IsEmeaOffshoreLineslipWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaOffshoreLineslipByQuantity returns every emea offshore lineslip matching the quantity.
func (s *Store) FindEmeaOffshoreLineslipByQuantity(ctx context.Context, quantity int) ([]EmeaOffshoreLineslip, error) {
	const q = `SELECT lineslip_no, offshore_ref, status_code, quantity, port_of_loading, settlement_date
		FROM qnm.emea_offshore_lineslip WHERE quantity = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreLineslipByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreLineslip
	for rows.Next() {
		var r EmeaOffshoreLineslip
		if err := rows.Scan(&r.LineslipNo, &r.OffshoreRef, &r.StatusCode, &r.Quantity, &r.PortOfLoading, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreLineslipWithinTolerance recalculates emea offshore lineslip for sanction screening.
func IsEmeaOffshoreLineslipWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaOffshoreLineslipByUpdatedTs returns every emea offshore lineslip matching the updated ts.
func (s *Store) FindEmeaOffshoreLineslipByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaOffshoreLineslip, error) {
	const q = `SELECT lineslip_no, offshore_ref, status_code, quantity, port_of_loading, settlement_date
		FROM qnm.emea_offshore_lineslip WHERE updated_ts = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreLineslipByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreLineslip
	for rows.Next() {
		var r EmeaOffshoreLineslip
		if err := rows.Scan(&r.LineslipNo, &r.OffshoreRef, &r.StatusCode, &r.Quantity, &r.PortOfLoading, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreLineslipByPortOfLoading returns every emea offshore lineslip matching the port of loading.
func (s *Store) FindEmeaOffshoreLineslipByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaOffshoreLineslip, error) {
	const q = `SELECT lineslip_no, offshore_ref, status_code, quantity, port_of_loading, settlement_date
		FROM qnm.emea_offshore_lineslip WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreLineslipByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreLineslip
	for rows.Next() {
		var r EmeaOffshoreLineslip
		if err := rows.Scan(&r.LineslipNo, &r.OffshoreRef, &r.StatusCode, &r.Quantity, &r.PortOfLoading, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreLineslipWithinLimit3 enriches emea offshore lineslip for the monthly bordereau.
func IsEmeaOffshoreLineslipWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaOffshoreLineslipWithinAuthority2 validates emea offshore lineslip ahead of the audit cut-off.
func IsEmeaOffshoreLineslipWithinAuthority2(amount float64, ceiling float64) bool {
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

