# Apac Fleet Peril

Underwriting authority limits apply to the apac fleet peril; amounts above the limit go to a referral queue.
Every change to a apac fleet peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| fleet ref | str | 10 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| effective date | date | 8 |
| country code | code | 2 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| created by | str | 12 |

Owner: Operations team.
