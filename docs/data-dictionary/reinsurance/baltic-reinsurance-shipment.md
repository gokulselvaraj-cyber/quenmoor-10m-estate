# Baltic Reinsurance Shipment

Underwriting authority limits apply to the baltic reinsurance shipment; amounts above the limit go to a referral queue.
Every change to a baltic reinsurance shipment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| shipment no | str | 12 |
| reinsurance ref | str | 16 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| cargo class | code | 4 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Operations team.
