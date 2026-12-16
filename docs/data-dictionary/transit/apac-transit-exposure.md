# Apac Transit Exposure

Underwriting authority limits apply to the apac transit exposure; amounts above the limit go to a referral queue.
Every change to a apac transit exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| transit ref | str | 12 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| line count | int | 5 |
| settlement date | date | 8 |
| cargo class | code | 4 |

Owner: Claims team.
