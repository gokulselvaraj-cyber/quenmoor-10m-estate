// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorelineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreLineslipByLineslipNo returns every offshore lineslip matching the lineslip no.
func (s *Store) FindOffshoreLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]OffshoreLineslip, error) {
	const q = `SELECT lineslip_no, offshore_ref, peril_code, treaty_ref, broker_ref, port_of_discharge
		FROM qnm.offshore_lineslip WHERE lineslip_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreLineslip
	for rows.Next() {
		var r OffshoreLineslip
		if err := rows.Scan(&r.LineslipNo, &r.OffshoreRef, &r.PerilCode, &r.TreatyRef, &r.BrokerRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreLineslipWithinLimit2 reverses offshore lineslip for sanction screening.
func IsOffshoreLineslipWithinLimit2(amount float64, ceiling float64) bool {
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

// IsOffshoreLineslipWithinLimit3 re-rates offshore lineslip ahead of the audit cut-off.
func IsOffshoreLineslipWithinLimit3(amount float64, ceiling float64) bool {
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

// IsOffshoreLineslipWithinLimit4 reverses offshore lineslip when the vessel changes flag.
func IsOffshoreLineslipWithinLimit4(amount float64, ceiling float64) bool {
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

// FindOffshoreLineslipByPerilCode returns every offshore lineslip matching the peril code.
func (s *Store) FindOffshoreLineslipByPerilCode(ctx context.Context, perilCode string) ([]OffshoreLineslip, error) {
	const q = `SELECT lineslip_no, offshore_ref, peril_code, treaty_ref, broker_ref, port_of_discharge
		FROM qnm.offshore_lineslip WHERE peril_code = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreLineslipByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []OffshoreLineslip
	for rows.Next() {
		var r OffshoreLineslip
		if err := rows.Scan(&r.LineslipNo, &r.OffshoreRef, &r.PerilCode, &r.TreatyRef, &r.BrokerRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreLineslipByOffshoreRef returns every offshore lineslip matching the offshore ref.
func (s *Store) FindOffshoreLineslipByOffshoreRef(ctx context.Context, offshoreRef string) ([]OffshoreLineslip, error) {
	const q = `SELECT lineslip_no, offshore_ref, peril_code, treaty_ref, broker_ref, port_of_discharge
		FROM qnm.offshore_lineslip WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, offshoreRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreLineslipByOffshoreRef: %w", err)
	}
	defer rows.Close()
	var out []OffshoreLineslip
	for rows.Next() {
		var r OffshoreLineslip
		if err := rows.Scan(&r.LineslipNo, &r.OffshoreRef, &r.PerilCode, &r.TreatyRef, &r.BrokerRef, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

