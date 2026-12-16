# Iberia1Fleet Exclusion

Every change to a iberia1fleet exclusion is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1fleet exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| fleet ref | str | 12 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| status code | code | 3 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| port of loading | str | 5 |

Owner: Reinsurance team.
