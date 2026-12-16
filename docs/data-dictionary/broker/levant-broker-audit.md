# Levant Broker Audit

The levant broker audit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant broker audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| broker ref | str | 12 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| country code | code | 2 |
| effective date | date | 8 |
| priority | int | 3 |
| created by | str | 12 |
| container count | int | 5 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
