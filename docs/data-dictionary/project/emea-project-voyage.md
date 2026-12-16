# Emea Project Voyage

Underwriting authority limits apply to the emea project voyage; amounts above the limit go to a referral queue.
The nightly batch picks up open emea project voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| project ref | str | 16 |
| effective date | date | 8 |
| broker ref | str | 14 |
| peril code | code | 4 |
| remarks | str | 120 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| settlement date | date | 8 |

Owner: Finance team.
