# Gulf1Offshore Audit

The nightly batch picks up open gulf1offshore audit records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1offshore audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| offshore ref | str | 12 |
| country code | code | 2 |
| status code | code | 3 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| container count | int | 5 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| effective date | date | 8 |

Owner: Operations team.
