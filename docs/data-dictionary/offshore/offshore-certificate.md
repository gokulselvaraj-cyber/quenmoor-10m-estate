# Offshore Certificate

Every change to a offshore certificate is written to the audit table with the user id and a timestamp.
The nightly batch picks up open offshore certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| offshore ref | str | 10 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Operations team.
