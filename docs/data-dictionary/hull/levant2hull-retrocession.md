# Levant2Hull Retrocession

Underwriting authority limits apply to the levant2hull retrocession; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2hull retrocession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| hull ref | str | 12 |
| created by | str | 12 |
| country code | code | 2 |
| priority | int | 3 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
