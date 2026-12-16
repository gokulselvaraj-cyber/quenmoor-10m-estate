      * ==================================================================
      * COPYBOOK : CERM06TN - NORDIC1MARINE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERM06TN.
           05  CERM-REC-TYPE        PIC X(2).
           05  CERM-CERTIFICATE-NO        PIC X(12).
           05  CERM-MARINE-REF            PIC X(10).
           05  CERM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERM-PORT-OF-DISCHARGE     PIC X(5).
           05  CERM-APPROVED-FLAG         PIC X.
           05  CERM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERM-SURVEYOR-REF          PIC X(12).
           05  CERM-LIEN-FLAG             PIC X.
           05  CERM-COUNTRY-CODE          PIC X(2).
           05  CERM-CONTACT-EMAIL         PIC X(80).
           05  CERM-FILLER          PIC X(27).
