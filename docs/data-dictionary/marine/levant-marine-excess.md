# Levant Marine Excess

Underwriting authority limits apply to the levant marine excess; amounts above the limit go to a referral queue.
The nightly batch picks up open levant marine excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| marine ref | str | 10 |
| net amount | dec | 15 |
| created by | str | 12 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
