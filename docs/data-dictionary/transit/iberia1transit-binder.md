# Iberia1Transit Binder

Every change to a iberia1transit binder is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1transit binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| transit ref | str | 10 |
| remarks | str | 120 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| quantity | int | 9 |
| rate pct | dec | 7 |

Owner: Finance team.
