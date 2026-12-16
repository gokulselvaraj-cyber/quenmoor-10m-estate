# Emea1Broker Retrocession

The nightly batch picks up open emea1broker retrocession records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea1broker retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| broker ref | str | 10 |
| quantity | int | 9 |
| currency code | code | 3 |
| created ts | ts | 26 |
| status code | code | 3 |
| container count | int | 5 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| line count | int | 5 |
| vessel name | str | 40 |

Owner: Claims team.
