# Levant Hull Statement

The nightly batch picks up open levant hull statement records and carries them into the bordereau extract.
Every change to a levant hull statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| hull ref | str | 12 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| status code | code | 3 |
| insured name | str | 60 |
| effective date | date | 8 |

Owner: Operations team.
