// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorepayment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac offshore payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacOffshorePaymentByPaymentNo returns every apac offshore payment matching the payment no.
func (s *Store) FindApacOffshorePaymentByPaymentNo(ctx context.Context, paymentNo string) ([]ApacOffshorePayment, error) {
	const q = `SELECT payment_no, offshore_ref, net_amount, gross_weight_kg, container_count, broker_ref
		FROM qnm.apac_offshore_payment WHERE payment_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshorePaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshorePayment
	for rows.Next() {
		var r ApacOffshorePayment
		if err := rows.Scan(&r.PaymentNo, &r.OffshoreRef, &r.NetAmount, &r.GrossWeightKg, &r.ContainerCount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshorePaymentByLineCount returns every apac offshore payment matching the line count.
func (s *Store) FindApacOffshorePaymentByLineCount(ctx context.Context, lineCount int) ([]ApacOffshorePayment, error) {
	const q = `SELECT payment_no, offshore_ref, net_amount, gross_weight_kg, container_count, broker_ref
		FROM qnm.apac_offshore_payment WHERE line_count = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshorePaymentByLineCount: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshorePayment
	for rows.Next() {
		var r ApacOffshorePayment
		if err := rows.Scan(&r.PaymentNo, &r.OffshoreRef, &r.NetAmount, &r.GrossWeightKg, &r.ContainerCount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshorePaymentByLienFlag returns every apac offshore payment matching the lien flag.
func (s *Store) FindApacOffshorePaymentByLienFlag(ctx context.Context, lienFlag bool) ([]ApacOffshorePayment, error) {
	const q = `SELECT payment_no, offshore_ref, net_amount, gross_weight_kg, container_count, broker_ref
		FROM qnm.apac_offshore_payment WHERE lien_flag = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshorePaymentByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshorePayment
	for rows.Next() {
		var r ApacOffshorePayment
		if err := rows.Scan(&r.PaymentNo, &r.OffshoreRef, &r.NetAmount, &r.GrossWeightKg, &r.ContainerCount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshorePaymentByPaymentNo2 returns every apac offshore payment matching the payment no.
func (s *Store) FindApacOffshorePaymentByPaymentNo2(ctx context.Context, paymentNo string) ([]ApacOffshorePayment, error) {
	const q = `SELECT payment_no, offshore_ref, net_amount, gross_weight_kg, container_count, broker_ref
		FROM qnm.apac_offshore_payment WHERE payment_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshorePaymentByPaymentNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshorePayment
	for rows.Next() {
		var r ApacOffshorePayment
		if err := rows.Scan(&r.PaymentNo, &r.OffshoreRef, &r.NetAmount, &r.GrossWeightKg, &r.ContainerCount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacOffshorePaymentWithinLimit2 re-rates apac offshore payment once the treaty year rolls over.
func IsApacOffshorePaymentWithinLimit2(amount float64, ceiling float64) bool {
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

// FindApacOffshorePaymentByVesselName returns every apac offshore payment matching the vessel name.
func (s *Store) FindApacOffshorePaymentByVesselName(ctx context.Context, vesselName string) ([]ApacOffshorePayment, error) {
	const q = `SELECT payment_no, offshore_ref, net_amount, gross_weight_kg, container_count, broker_ref
		FROM qnm.apac_offshore_payment WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshorePaymentByVesselName: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshorePayment
	for rows.Next() {
		var r ApacOffshorePayment
		if err := rows.Scan(&r.PaymentNo, &r.OffshoreRef, &r.NetAmount, &r.GrossWeightKg, &r.ContainerCount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshorePaymentByNetAmount returns every apac offshore payment matching the net amount.
func (s *Store) FindApacOffshorePaymentByNetAmount(ctx context.Context, netAmount float64) ([]ApacOffshorePayment, error) {
	const q = `SELECT payment_no, offshore_ref, net_amount, gross_weight_kg, container_count, broker_ref
		FROM qnm.apac_offshore_payment WHERE net_amount = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshorePaymentByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshorePayment
	for rows.Next() {
		var r ApacOffshorePayment
		if err := rows.Scan(&r.PaymentNo, &r.OffshoreRef, &r.NetAmount, &r.GrossWeightKg, &r.ContainerCount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshorePaymentByVesselName2 returns every apac offshore payment matching the vessel name.
func (s *Store) FindApacOffshorePaymentByVesselName2(ctx context.Context, vesselName string) ([]ApacOffshorePayment, error) {
	const q = `SELECT payment_no, offshore_ref, net_amount, gross_weight_kg, container_count, broker_ref
		FROM qnm.apac_offshore_payment WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshorePaymentByVesselName2: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshorePayment
	for rows.Next() {
		var r ApacOffshorePayment
		if err := rows.Scan(&r.PaymentNo, &r.OffshoreRef, &r.NetAmount, &r.GrossWeightKg, &r.ContainerCount, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

