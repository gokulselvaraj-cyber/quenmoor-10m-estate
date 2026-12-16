# Iberia Storage Certificate

Underwriting authority limits apply to the iberia storage certificate; amounts above the limit go to a referral queue.
The nightly batch picks up open iberia storage certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| storage ref | str | 16 |
| net amount | dec | 15 |
| line count | int | 5 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| remarks | str | 120 |

Owner: Operations team.
