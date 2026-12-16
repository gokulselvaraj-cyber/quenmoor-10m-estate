# Apac1Fleet Incident

The apac1fleet incident is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1fleet incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| fleet ref | str | 12 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| country code | code | 2 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| container count | int | 5 |
| peril code | code | 4 |

Owner: Claims team.
