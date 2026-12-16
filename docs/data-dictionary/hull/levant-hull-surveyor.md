# Levant Hull Surveyor

Every change to a levant hull surveyor is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant hull surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| hull ref | str | 16 |
| net amount | dec | 15 |
| effective date | date | 8 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| line count | int | 5 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| lien flag | bool | 1 |

Owner: Operations team.
