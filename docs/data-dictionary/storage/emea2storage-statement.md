# Emea2Storage Statement

Every change to a emea2storage statement is written to the audit table with the user id and a timestamp.
Every change to a emea2storage statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| storage ref | str | 10 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |

Owner: Underwriting team.
