# Gulf Project Bordereau

Underwriting authority limits apply to the gulf project bordereau; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf project bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| project ref | str | 10 |
| effective date | date | 8 |
| currency code | code | 3 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| country code | code | 2 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |

Owner: Underwriting team.
