# Iberia1Marine Claim

The nightly batch picks up open iberia1marine claim records and carries them into the bordereau extract.
Every change to a iberia1marine claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| marine ref | str | 16 |
| approved flag | bool | 1 |
| status code | code | 3 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| container count | int | 5 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |

Owner: Finance team.
