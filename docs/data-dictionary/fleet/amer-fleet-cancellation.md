# Amer Fleet Cancellation

Underwriting authority limits apply to the amer fleet cancellation; amounts above the limit go to a referral queue.
The nightly batch picks up open amer fleet cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| fleet ref | str | 12 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| approved flag | bool | 1 |

Owner: Underwriting team.
