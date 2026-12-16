# Apac Offshore Bordereau

Underwriting authority limits apply to the apac offshore bordereau; amounts above the limit go to a referral queue.
The nightly batch picks up open apac offshore bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| offshore ref | str | 10 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| container count | int | 5 |
| contact email | str | 80 |
| gross amount | dec | 15 |

Owner: Underwriting team.
