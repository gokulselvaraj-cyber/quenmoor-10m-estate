# Iberia1Marine Deductible

Underwriting authority limits apply to the iberia1marine deductible; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia1marine deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| marine ref | str | 16 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| vessel name | str | 40 |
| priority | int | 3 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| cargo class | code | 4 |

Owner: Underwriting team.
