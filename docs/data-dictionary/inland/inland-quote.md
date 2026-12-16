# Inland Quote

The nightly batch picks up open inland quote records and carries them into the bordereau extract.
Underwriting authority limits apply to the inland quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| inland ref | str | 12 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| line count | int | 5 |
| peril code | code | 4 |
| created ts | ts | 26 |
| effective date | date | 8 |
| updated ts | ts | 26 |

Owner: Underwriting team.
