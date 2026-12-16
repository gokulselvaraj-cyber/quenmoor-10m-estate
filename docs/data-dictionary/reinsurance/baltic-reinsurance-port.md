# Baltic Reinsurance Port

Underwriting authority limits apply to the baltic reinsurance port; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic reinsurance port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| reinsurance ref | str | 10 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| created ts | ts | 26 |

Owner: Underwriting team.
