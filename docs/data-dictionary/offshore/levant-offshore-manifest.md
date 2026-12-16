# Levant Offshore Manifest

The nightly batch picks up open levant offshore manifest records and carries them into the bordereau extract.
Every change to a levant offshore manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| offshore ref | str | 16 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| country code | code | 2 |

Owner: Underwriting team.
