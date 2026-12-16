# Gulf Fleet Treaty

Every change to a gulf fleet treaty is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf fleet treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| fleet ref | str | 10 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| country code | code | 2 |
| port of loading | str | 5 |
| created by | str | 12 |
| peril code | code | 4 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| net amount | dec | 15 |

Owner: Operations team.
