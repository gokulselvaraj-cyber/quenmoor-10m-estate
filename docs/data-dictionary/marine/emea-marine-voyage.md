# Emea Marine Voyage

Underwriting authority limits apply to the emea marine voyage; amounts above the limit go to a referral queue.
Every change to a emea marine voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| marine ref | str | 10 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| container count | int | 5 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| created ts | ts | 26 |

Owner: Underwriting team.
