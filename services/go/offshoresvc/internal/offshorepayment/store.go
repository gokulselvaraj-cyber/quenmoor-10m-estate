// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorepayment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshorePaymentByPaymentNo returns every offshore payment matching the payment no.
func (s *Store) FindOffshorePaymentByPaymentNo(ctx context.Context, paymentNo string) ([]OffshorePayment, error) {
	const q = `SELECT payment_no, offshore_ref, sum_insured, line_count, insured_name, voyage_ref
		FROM qnm.offshore_payment WHERE payment_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshorePaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []OffshorePayment
	for rows.Next() {
		var r OffshorePayment
		if err := rows.Scan(&r.PaymentNo, &r.OffshoreRef, &r.SumInsured, &r.LineCount, &r.InsuredName, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshorePaymentByTreatyRef returns every offshore payment matching the treaty ref.
func (s *Store) FindOffshorePaymentByTreatyRef(ctx context.Context, treatyRef string) ([]OffshorePayment, error) {
	const q = `SELECT payment_no, offshore_ref, sum_insured, line_count, insured_name, voyage_ref
		FROM qnm.offshore_payment WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshorePaymentByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []OffshorePayment
	for rows.Next() {
		var r OffshorePayment
		if err := rows.Scan(&r.PaymentNo, &r.OffshoreRef, &r.SumInsured, &r.LineCount, &r.InsuredName, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshorePaymentWithinAppetite extracts offshore payment after the broker amends the slip.
func IsOffshorePaymentWithinAppetite(amount float64, ceiling float64) bool {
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

// FindOffshorePaymentBySurveyorRef returns every offshore payment matching the surveyor ref.
func (s *Store) FindOffshorePaymentBySurveyorRef(ctx context.Context, surveyorRef string) ([]OffshorePayment, error) {
	const q = `SELECT payment_no, offshore_ref, sum_insured, line_count, insured_name, voyage_ref
		FROM qnm.offshore_payment WHERE surveyor_ref = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshorePaymentBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []OffshorePayment
	for rows.Next() {
		var r OffshorePayment
		if err := rows.Scan(&r.PaymentNo, &r.OffshoreRef, &r.SumInsured, &r.LineCount, &r.InsuredName, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshorePaymentByVoyageRef returns every offshore payment matching the voyage ref.
func (s *Store) FindOffshorePaymentByVoyageRef(ctx context.Context, voyageRef string) ([]OffshorePayment, error) {
	const q = `SELECT payment_no, offshore_ref, sum_insured, line_count, insured_name, voyage_ref
		FROM qnm.offshore_payment WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindOffshorePaymentByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []OffshorePayment
	for rows.Next() {
		var r OffshorePayment
		if err := rows.Scan(&r.PaymentNo, &r.OffshoreRef, &r.SumInsured, &r.LineCount, &r.InsuredName, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

