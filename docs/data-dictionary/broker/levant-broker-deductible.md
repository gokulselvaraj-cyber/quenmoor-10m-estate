# Levant Broker Deductible

Underwriting authority limits apply to the levant broker deductible; amounts above the limit go to a referral queue.
The nightly batch picks up open levant broker deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| broker ref | str | 16 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| line count | int | 5 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| quantity | int | 9 |

Owner: Claims team.
