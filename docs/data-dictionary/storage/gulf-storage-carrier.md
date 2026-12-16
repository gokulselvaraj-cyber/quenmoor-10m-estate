# Gulf Storage Carrier

The nightly batch picks up open gulf storage carrier records and carries them into the bordereau extract.
Finance reconciles the gulf storage carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| storage ref | str | 16 |
| peril code | code | 4 |
| contact email | str | 80 |
| net amount | dec | 15 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| effective date | date | 8 |

Owner: Reinsurance team.
