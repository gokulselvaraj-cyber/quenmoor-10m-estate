// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitydocument

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads liability document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityDocumentByDocumentNo returns every liability document matching the document no.
func (s *Store) FindLiabilityDocumentByDocumentNo(ctx context.Context, documentNo string) ([]LiabilityDocument, error) {
	const q = `SELECT document_no, liability_ref, reserve_amount, port_of_loading, treaty_ref, country_code
		FROM qnm.liability_document WHERE document_no = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityDocument
	for rows.Next() {
		var r LiabilityDocument
		if err := rows.Scan(&r.DocumentNo, &r.LiabilityRef, &r.ReserveAmount, &r.PortOfLoading, &r.TreatyRef, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityDocumentBySettlementDate returns every liability document matching the settlement date.
func (s *Store) FindLiabilityDocumentBySettlementDate(ctx context.Context, settlementDate time.Time) ([]LiabilityDocument, error) {
	const q = `SELECT document_no, liability_ref, reserve_amount, port_of_loading, treaty_ref, country_code
		FROM qnm.liability_document WHERE settlement_date = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityDocumentBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []LiabilityDocument
	for rows.Next() {
		var r LiabilityDocument
		if err := rows.Scan(&r.DocumentNo, &r.LiabilityRef, &r.ReserveAmount, &r.PortOfLoading, &r.TreatyRef, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityDocumentWithinAuthority3 reports on liability document when the vessel changes flag.
func IsLiabilityDocumentWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

