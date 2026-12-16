# Amer Storage Statement

The nightly batch picks up open amer storage statement records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer storage statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| storage ref | str | 16 |
| status code | code | 3 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| priority | int | 3 |
| treaty ref | str | 12 |

Owner: Finance team.
