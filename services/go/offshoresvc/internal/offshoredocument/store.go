// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoredocument

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads offshore document data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreDocumentByDocumentNo returns every offshore document matching the document no.
func (s *Store) FindOffshoreDocumentByDocumentNo(ctx context.Context, documentNo string) ([]OffshoreDocument, error) {
	const q = `SELECT document_no, offshore_ref, line_count, reserve_amount, tax_amount, cancelled_flag
		FROM qnm.offshore_document WHERE document_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, documentNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreDocumentByDocumentNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreDocument
	for rows.Next() {
		var r OffshoreDocument
		if err := rows.Scan(&r.DocumentNo, &r.OffshoreRef, &r.LineCount, &r.ReserveAmount, &r.TaxAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreDocumentByTaxAmount returns every offshore document matching the tax amount.
func (s *Store) FindOffshoreDocumentByTaxAmount(ctx context.Context, taxAmount float64) ([]OffshoreDocument, error) {
	const q = `SELECT document_no, offshore_ref, line_count, reserve_amount, tax_amount, cancelled_flag
		FROM qnm.offshore_document WHERE tax_amount = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreDocumentByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []OffshoreDocument
	for rows.Next() {
		var r OffshoreDocument
		if err := rows.Scan(&r.DocumentNo, &r.OffshoreRef, &r.LineCount, &r.ReserveAmount, &r.TaxAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreDocumentByTaxAmount2 returns every offshore document matching the tax amount.
func (s *Store) FindOffshoreDocumentByTaxAmount2(ctx context.Context, taxAmount float64) ([]OffshoreDocument, error) {
	const q = `SELECT document_no, offshore_ref, line_count, reserve_amount, tax_amount, cancelled_flag
		FROM qnm.offshore_document WHERE tax_amount = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreDocumentByTaxAmount2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreDocument
	for rows.Next() {
		var r OffshoreDocument
		if err := rows.Scan(&r.DocumentNo, &r.OffshoreRef, &r.LineCount, &r.ReserveAmount, &r.TaxAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreDocumentByCreatedBy returns every offshore document matching the created by.
func (s *Store) FindOffshoreDocumentByCreatedBy(ctx context.Context, createdBy string) ([]OffshoreDocument, error) {
	const q = `SELECT document_no, offshore_ref, line_count, reserve_amount, tax_amount, cancelled_flag
		FROM qnm.offshore_document WHERE created_by = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreDocumentByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []OffshoreDocument
	for rows.Next() {
		var r OffshoreDocument
		if err := rows.Scan(&r.DocumentNo, &r.OffshoreRef, &r.LineCount, &r.ReserveAmount, &r.TaxAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreDocumentWithinTolerance2 flags offshore document for the quarter-end accrual.
func IsOffshoreDocumentWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsOffshoreDocumentWithinTolerance3 reverses offshore document when the surveyor report arrives.
func IsOffshoreDocumentWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindOffshoreDocumentByLineCount returns every offshore document matching the line count.
func (s *Store) FindOffshoreDocumentByLineCount(ctx context.Context, lineCount int) ([]OffshoreDocument, error) {
	const q = `SELECT document_no, offshore_ref, line_count, reserve_amount, tax_amount, cancelled_flag
		FROM qnm.offshore_document WHERE line_count = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreDocumentByLineCount: %w", err)
	}
	defer rows.Close()
	var out []OffshoreDocument
	for rows.Next() {
		var r OffshoreDocument
		if err := rows.Scan(&r.DocumentNo, &r.OffshoreRef, &r.LineCount, &r.ReserveAmount, &r.TaxAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreDocumentByCancelledFlag returns every offshore document matching the cancelled flag.
func (s *Store) FindOffshoreDocumentByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]OffshoreDocument, error) {
	const q = `SELECT document_no, offshore_ref, line_count, reserve_amount, tax_amount, cancelled_flag
		FROM qnm.offshore_document WHERE cancelled_flag = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreDocumentByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []OffshoreDocument
	for rows.Next() {
		var r OffshoreDocument
		if err := rows.Scan(&r.DocumentNo, &r.OffshoreRef, &r.LineCount, &r.ReserveAmount, &r.TaxAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreDocumentBySettlementDate returns every offshore document matching the settlement date.
func (s *Store) FindOffshoreDocumentBySettlementDate(ctx context.Context, settlementDate time.Time) ([]OffshoreDocument, error) {
	const q = `SELECT document_no, offshore_ref, line_count, reserve_amount, tax_amount, cancelled_flag
		FROM qnm.offshore_document WHERE settlement_date = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreDocumentBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []OffshoreDocument
	for rows.Next() {
		var r OffshoreDocument
		if err := rows.Scan(&r.DocumentNo, &r.OffshoreRef, &r.LineCount, &r.ReserveAmount, &r.TaxAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

