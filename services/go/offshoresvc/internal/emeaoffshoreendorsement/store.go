// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea offshore endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaOffshoreEndorsementByEndorsementNo returns every emea offshore endorsement matching the endorsement no.
func (s *Store) FindEmeaOffshoreEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]EmeaOffshoreEndorsement, error) {
	const q = `SELECT endorsement_no, offshore_ref, status_code, currency_code, effective_date, port_of_discharge
		FROM qnm.emea_offshore_endorsement WHERE endorsement_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreEndorsement
	for rows.Next() {
		var r EmeaOffshoreEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.OffshoreRef, &r.StatusCode, &r.CurrencyCode, &r.EffectiveDate, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaOffshoreEndorsementByStatusCode returns every emea offshore endorsement matching the status code.
func (s *Store) FindEmeaOffshoreEndorsementByStatusCode(ctx context.Context, statusCode string) ([]EmeaOffshoreEndorsement, error) {
	const q = `SELECT endorsement_no, offshore_ref, status_code, currency_code, effective_date, port_of_discharge
		FROM qnm.emea_offshore_endorsement WHERE status_code = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaOffshoreEndorsementByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaOffshoreEndorsement
	for rows.Next() {
		var r EmeaOffshoreEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.OffshoreRef, &r.StatusCode, &r.CurrencyCode, &r.EffectiveDate, &r.PortOfDischarge); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaOffshoreEndorsementWithinLimit2 extracts emea offshore endorsement ahead of the audit cut-off.
func IsEmeaOffshoreEndorsementWithinLimit2(amount float64, ceiling float64) bool {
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

