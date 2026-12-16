# Amer1Transit Statement

Every change to a amer1transit statement is written to the audit table with the user id and a timestamp.
Every change to a amer1transit statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| transit ref | str | 12 |
| line count | int | 5 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| status code | code | 3 |
| vessel name | str | 40 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| expiry date | date | 8 |

Owner: Claims team.
