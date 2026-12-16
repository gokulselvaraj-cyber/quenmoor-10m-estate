// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargostatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoStatementByStatementNo returns every cargo statement matching the statement no.
func (s *Store) FindCargoStatementByStatementNo(ctx context.Context, statementNo string) ([]CargoStatement, error) {
	const q = `SELECT statement_no, cargo_ref, lien_flag, country_code, port_of_discharge, created_ts
		FROM qnm.cargo_statement WHERE statement_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []CargoStatement
	for rows.Next() {
		var r CargoStatement
		if err := rows.Scan(&r.StatementNo, &r.CargoRef, &r.LienFlag, &r.CountryCode, &r.PortOfDischarge, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoStatementByCountryCode returns every cargo statement matching the country code.
func (s *Store) FindCargoStatementByCountryCode(ctx context.Context, countryCode string) ([]CargoStatement, error) {
	const q = `SELECT statement_no, cargo_ref, lien_flag, country_code, port_of_discharge, created_ts
		FROM qnm.cargo_statement WHERE country_code = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindCargoStatementByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []CargoStatement
	for rows.Next() {
		var r CargoStatement
		if err := rows.Scan(&r.StatementNo, &r.CargoRef, &r.LienFlag, &r.CountryCode, &r.PortOfDischarge, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoStatementWithinAuthority2 enriches cargo statement so finance can reconcile.
func IsCargoStatementWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsCargoStatementWithinTolerance4 flags cargo statement when the vessel changes flag.
func IsCargoStatementWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsCargoStatementWithinLimit3 archives cargo statement when the vessel changes flag.
func IsCargoStatementWithinLimit3(amount float64, ceiling float64) bool {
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

// IsCargoStatementWithinAuthority3 reverses cargo statement once the treaty year rolls over.
func IsCargoStatementWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindCargoStatementByCurrencyCode returns every cargo statement matching the currency code.
func (s *Store) FindCargoStatementByCurrencyCode(ctx context.Context, currencyCode string) ([]CargoStatement, error) {
	const q = `SELECT statement_no, cargo_ref, lien_flag, country_code, port_of_discharge, created_ts
		FROM qnm.cargo_statement WHERE currency_code = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindCargoStatementByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []CargoStatement
	for rows.Next() {
		var r CargoStatement
		if err := rows.Scan(&r.StatementNo, &r.CargoRef, &r.LienFlag, &r.CountryCode, &r.PortOfDischarge, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

