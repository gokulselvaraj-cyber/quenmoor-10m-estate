# Emea Project Salvage

Every change to a emea project salvage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea project salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| project ref | str | 12 |
| currency code | code | 3 |
| peril code | code | 4 |
| effective date | date | 8 |
| created by | str | 12 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| line count | int | 5 |

Owner: Finance team.
