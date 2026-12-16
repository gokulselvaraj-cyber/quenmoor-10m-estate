# Emea1Project Salvage

Underwriting authority limits apply to the emea1project salvage; amounts above the limit go to a referral queue.
The nightly batch picks up open emea1project salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| project ref | str | 10 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| expiry date | date | 8 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| port of loading | str | 5 |

Owner: Operations team.
