# Iberia1Fleet Salvage

Every change to a iberia1fleet salvage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia1fleet salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| fleet ref | str | 10 |
| contact email | str | 80 |
| net amount | dec | 15 |
| quantity | int | 9 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Operations team.
