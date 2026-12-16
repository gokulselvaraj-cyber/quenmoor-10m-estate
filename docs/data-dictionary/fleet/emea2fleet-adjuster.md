# Emea2Fleet Adjuster

The nightly batch picks up open emea2fleet adjuster records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2fleet adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| fleet ref | str | 10 |
| priority | int | 3 |
| container count | int | 5 |
| currency code | code | 3 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| peril code | code | 4 |
| vessel name | str | 40 |

Owner: Finance team.
