# Iberia1Transit Settlement

Every change to a iberia1transit settlement is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1transit settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| transit ref | str | 12 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| effective date | date | 8 |
| remarks | str | 120 |
| country code | code | 2 |

Owner: Claims team.
