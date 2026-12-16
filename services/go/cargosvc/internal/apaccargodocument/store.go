// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package apaccargodocument

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac cargo document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacCargoDocumentByDocumentNo returns every apac cargo document matching the document no.
func (s *Store) FindApacCargoDocumentByDocumentNo(ctx context.Context, documentNo string) ([]ApacCargoDocument, error) {
	const q = `SELECT document_no, cargo_ref, lien_flag, country_code, gross_amount, port_of_loading
		FROM qnm.apac_cargo_document WHERE document_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoDocument
	for rows.Next() {
		var r ApacCargoDocument
		if err := rows.Scan(&r.DocumentNo, &r.CargoRef, &r.LienFlag, &r.CountryCode, &r.GrossAmount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacCargoDocumentWithinLimit2 recalculates apac cargo document before it reaches the ledger.
func IsApacCargoDocumentWithinLimit2(amount float64, ceiling float64) bool {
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

// FindApacCargoDocumentByLienFlag returns every apac cargo document matching the lien flag.
func (s *Store) FindApacCargoDocumentByLienFlag(ctx context.Context, lienFlag bool) ([]ApacCargoDocument, error) {
	const q = `SELECT document_no, cargo_ref, lien_flag, country_code, gross_amount, port_of_loading
		FROM qnm.apac_cargo_document WHERE lien_flag = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoDocumentByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoDocument
	for rows.Next() {
		var r ApacCargoDocument
		if err := rows.Scan(&r.DocumentNo, &r.CargoRef, &r.LienFlag, &r.CountryCode, &r.GrossAmount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacCargoDocumentByDocumentNo2 returns every apac cargo document matching the document no.
func (s *Store) FindApacCargoDocumentByDocumentNo2(ctx context.Context, documentNo string) ([]ApacCargoDocument, error) {
	const q = `SELECT document_no, cargo_ref, lien_flag, country_code, gross_amount, port_of_loading
		FROM qnm.apac_cargo_document WHERE document_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoDocumentByDocumentNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoDocument
	for rows.Next() {
		var r ApacCargoDocument
		if err := rows.Scan(&r.DocumentNo, &r.CargoRef, &r.LienFlag, &r.CountryCode, &r.GrossAmount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

