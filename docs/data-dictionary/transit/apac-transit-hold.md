# Apac Transit Hold

Every change to a apac transit hold is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac transit hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| transit ref | str | 12 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| country code | code | 2 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| container count | int | 5 |

Owner: Claims team.
