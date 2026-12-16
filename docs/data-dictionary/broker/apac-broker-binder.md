# Apac Broker Binder

The nightly batch picks up open apac broker binder records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac broker binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| broker ref | str | 10 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| line count | int | 5 |
| contact email | str | 80 |
| net amount | dec | 15 |
| effective date | date | 8 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| container count | int | 5 |

Owner: Reinsurance team.
