# Gulf1Transit Cancellation

Underwriting authority limits apply to the gulf1transit cancellation; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1transit cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| transit ref | str | 10 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| contact email | str | 80 |

Owner: Claims team.
