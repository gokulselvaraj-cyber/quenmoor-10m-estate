# Levant2Fleet Depot

Underwriting authority limits apply to the levant2fleet depot; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2fleet depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| fleet ref | str | 10 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| broker ref | str | 14 |

Owner: Operations team.
