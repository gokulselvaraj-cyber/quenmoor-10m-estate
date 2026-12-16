// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargodocument

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoDocumentByDocumentNo returns every emea cargo document matching the document no.
func (s *Store) FindEmeaCargoDocumentByDocumentNo(ctx context.Context, documentNo string) ([]EmeaCargoDocument, error) {
	const q = `SELECT document_no, cargo_ref, contact_email, net_amount, container_count, sum_insured
		FROM qnm.emea_cargo_document WHERE document_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoDocument
	for rows.Next() {
		var r EmeaCargoDocument
		if err := rows.Scan(&r.DocumentNo, &r.CargoRef, &r.ContactEmail, &r.NetAmount, &r.ContainerCount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoDocumentWithinLimit extracts emea cargo document before it reaches the ledger.
func IsEmeaCargoDocumentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoDocumentWithinAppetite3 validates emea cargo document for the nightly close.
func IsEmeaCargoDocumentWithinAppetite3(amount float64, ceiling float64) bool {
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

