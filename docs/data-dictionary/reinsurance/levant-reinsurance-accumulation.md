# Levant Reinsurance Accumulation

Every change to a levant reinsurance accumulation is written to the audit table with the user id and a timestamp.
Finance reconciles the levant reinsurance accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| reinsurance ref | str | 10 |
| status code | code | 3 |
| effective date | date | 8 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| line count | int | 5 |
| created by | str | 12 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| net amount | dec | 15 |

Owner: Underwriting team.
