# Apac1Offshore Adjuster

Underwriting authority limits apply to the apac1offshore adjuster; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1offshore adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| offshore ref | str | 12 |
| rate pct | dec | 7 |
| line count | int | 5 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| peril code | code | 4 |
| contact email | str | 80 |
| country code | code | 2 |

Owner: Claims team.
