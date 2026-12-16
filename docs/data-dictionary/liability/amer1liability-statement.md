# Amer1Liability Statement

Every change to a amer1liability statement is written to the audit table with the user id and a timestamp.
Every change to a amer1liability statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| liability ref | str | 12 |
| net amount | dec | 15 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| line count | int | 5 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
