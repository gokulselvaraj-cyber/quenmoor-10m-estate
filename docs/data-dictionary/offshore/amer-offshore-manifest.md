# Amer Offshore Manifest

Every change to a amer offshore manifest is written to the audit table with the user id and a timestamp.
The nightly batch picks up open amer offshore manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| offshore ref | str | 12 |
| effective date | date | 8 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| contact email | str | 80 |
| country code | code | 2 |
| container count | int | 5 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
