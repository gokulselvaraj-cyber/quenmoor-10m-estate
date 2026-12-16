# Iberia Cargo Invoice

Every change to a iberia cargo invoice is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia cargo invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| cargo ref | str | 16 |
| contact email | str | 80 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| created by | str | 12 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| reserve amount | dec | 15 |

Owner: Finance team.
