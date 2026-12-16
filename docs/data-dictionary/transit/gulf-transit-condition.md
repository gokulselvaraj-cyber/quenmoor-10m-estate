# Gulf Transit Condition

Every change to a gulf transit condition is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf transit condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| transit ref | str | 16 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| quantity | int | 9 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
