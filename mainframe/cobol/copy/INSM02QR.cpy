      * ==================================================================
      * COPYBOOK : INSM02QR - NORDIC MARINE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM02QR.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSURED-NO            PIC X(12).
           05  INSM-MARINE-REF            PIC X(12).
           05  INSM-INSURED-NAME          PIC X(60).
           05  INSM-PERIL-CODE            PIC X(4).
           05  INSM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSM-LINE-COUNT            PIC S9(9) COMP.
           05  INSM-APPROVED-FLAG         PIC X.
           05  INSM-LIEN-FLAG             PIC X.
           05  INSM-PRIORITY              PIC S9(9) COMP.
           05  INSM-CANCELLED-FLAG        PIC X.
           05  INSM-CURRENCY-CODE         PIC X(3).
           05  INSM-VOYAGE-REF            PIC X(16).
           05  INSM-VESSEL-NAME           PIC X(40).
           05  INSM-QUANTITY              PIC S9(9) COMP.
           05  INSM-FILLER          PIC X(19).
