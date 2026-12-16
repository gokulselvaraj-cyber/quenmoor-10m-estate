# Cargo Exposure

Underwriting authority limits apply to the cargo exposure; amounts above the limit go to a referral queue.
The nightly batch picks up open cargo exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| cargo ref | str | 12 |
| contact email | str | 80 |
| peril code | code | 4 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| treaty ref | str | 12 |

Owner: Underwriting team.
