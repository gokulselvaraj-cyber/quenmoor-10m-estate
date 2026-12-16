# Apac Transit Condition

Underwriting authority limits apply to the apac transit condition; amounts above the limit go to a referral queue.
The nightly batch picks up open apac transit condition records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| transit ref | str | 12 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| quantity | int | 9 |
| net amount | dec | 15 |
| country code | code | 2 |
| peril code | code | 4 |

Owner: Finance team.
