# Emea2Cargo Endorsement

The nightly batch picks up open emea2cargo endorsement records and carries them into the bordereau extract.
Every change to a emea2cargo endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| cargo ref | str | 12 |
| broker ref | str | 14 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| country code | code | 2 |
| peril code | code | 4 |

Owner: Reinsurance team.
