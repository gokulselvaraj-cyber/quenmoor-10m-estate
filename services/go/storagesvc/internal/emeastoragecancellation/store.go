// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragecancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageCancellationByCancellationNo returns every emea storage cancellation matching the cancellation no.
func (s *Store) FindEmeaStorageCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]EmeaStorageCancellation, error) {
	const q = `SELECT cancellation_no, storage_ref, updated_ts, created_by, contact_email, net_amount
		FROM qnm.emea_storage_cancellation WHERE cancellation_no = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageCancellation
	for rows.Next() {
		var r EmeaStorageCancellation
		if err := rows.Scan(&r.CancellationNo, &r.StorageRef, &r.UpdatedTs, &r.CreatedBy, &r.ContactEmail, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageCancellationWithinAuthority2 reverses emea storage cancellation once the treaty year rolls over.
func IsEmeaStorageCancellationWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

