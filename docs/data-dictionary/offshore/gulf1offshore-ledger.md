# Gulf1Offshore Ledger

Underwriting authority limits apply to the gulf1offshore ledger; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1offshore ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| offshore ref | str | 16 |
| vessel name | str | 40 |
| currency code | code | 3 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| priority | int | 3 |
| sum insured | dec | 15 |

Owner: Claims team.
