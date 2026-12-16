# Gulf1Project Cession

Underwriting authority limits apply to the gulf1project cession; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1project cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| project ref | str | 16 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| approved flag | bool | 1 |

Owner: Operations team.
