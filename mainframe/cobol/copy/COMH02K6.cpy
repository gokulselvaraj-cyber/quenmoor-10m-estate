      * ==================================================================
      * COPYBOOK : COMH02K6 - NORDIC HULL COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMH02K6.
           05  COMH-REC-TYPE        PIC X(2).
           05  COMH-COMMISSION-NO         PIC X(12).
           05  COMH-HULL-REF              PIC X(16).
           05  COMH-STATUS-CODE           PIC X(3).
           05  COMH-BROKER-REF            PIC X(14).
           05  COMH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMH-VESSEL-NAME           PIC X(40).
           05  COMH-COUNTRY-CODE          PIC X(2).
           05  COMH-LINE-COUNT            PIC S9(9) COMP.
           05  COMH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMH-VOYAGE-REF            PIC X(16).
           05  COMH-PERIL-CODE            PIC X(4).
           05  COMH-TREATY-REF            PIC X(12).
           05  COMH-CONTACT-EMAIL         PIC X(80).
           05  COMH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMH-FILLER          PIC X(22).
