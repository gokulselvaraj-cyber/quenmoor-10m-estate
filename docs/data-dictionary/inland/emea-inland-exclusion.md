# Emea Inland Exclusion

The nightly batch picks up open emea inland exclusion records and carries them into the bordereau extract.
Every change to a emea inland exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| inland ref | str | 12 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| line count | int | 5 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| created by | str | 12 |
| effective date | date | 8 |

Owner: Operations team.
