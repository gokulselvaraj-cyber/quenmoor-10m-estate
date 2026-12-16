# Levant2Reinsurance Binder

Underwriting authority limits apply to the levant2reinsurance binder; amounts above the limit go to a referral queue.
Every change to a levant2reinsurance binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| reinsurance ref | str | 16 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| priority | int | 3 |

Owner: Operations team.
