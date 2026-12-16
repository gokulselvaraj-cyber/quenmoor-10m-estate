# Apac Reinsurance Hold

The nightly batch picks up open apac reinsurance hold records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac reinsurance hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| reinsurance ref | str | 12 |
| status code | code | 3 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| priority | int | 3 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| container count | int | 5 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |

Owner: Finance team.
