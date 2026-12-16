# Levant2Hull Depot

Underwriting authority limits apply to the levant2hull depot; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2hull depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| hull ref | str | 12 |
| contact email | str | 80 |
| broker ref | str | 14 |
| quantity | int | 9 |
| status code | code | 3 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| container count | int | 5 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| created by | str | 12 |

Owner: Operations team.
