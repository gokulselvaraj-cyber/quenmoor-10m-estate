# Gulf Cargo Renewal

The nightly batch picks up open gulf cargo renewal records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf cargo renewal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| cargo ref | str | 10 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| expiry date | date | 8 |

Owner: Underwriting team.
