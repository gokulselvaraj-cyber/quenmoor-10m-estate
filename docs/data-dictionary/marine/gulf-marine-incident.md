# Gulf Marine Incident

Underwriting authority limits apply to the gulf marine incident; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf marine incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| marine ref | str | 16 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
