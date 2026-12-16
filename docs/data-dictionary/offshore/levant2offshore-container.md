# Levant2Offshore Container

Underwriting authority limits apply to the levant2offshore container; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2offshore container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| offshore ref | str | 12 |
| status code | code | 3 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| peril code | code | 4 |
| country code | code | 2 |
| vessel name | str | 40 |
| settlement date | date | 8 |

Owner: Reinsurance team.
