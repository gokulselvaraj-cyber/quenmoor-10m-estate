# Amer1Offshore Renewal

Underwriting authority limits apply to the amer1offshore renewal; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1offshore renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| offshore ref | str | 12 |
| treaty ref | str | 12 |
| container count | int | 5 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| country code | code | 2 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| priority | int | 3 |

Owner: Finance team.
