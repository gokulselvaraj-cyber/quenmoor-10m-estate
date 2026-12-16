# Levant Fleet Rate

The nightly batch picks up open levant fleet rate records and carries them into the bordereau extract.
Finance reconciles the levant fleet rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| fleet ref | str | 12 |
| net amount | dec | 15 |
| created by | str | 12 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| insured name | str | 60 |
| currency code | code | 3 |

Owner: Reinsurance team.
