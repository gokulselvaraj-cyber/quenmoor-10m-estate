      * ==================================================================
      * COPYBOOK : PERH04QV - LEVANT HULL PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERH04QV.
           05  PERH-REC-TYPE        PIC X(2).
           05  PERH-PERIL-NO              PIC X(12).
           05  PERH-HULL-REF              PIC X(16).
           05  PERH-CREATED-BY            PIC X(12).
           05  PERH-LINE-COUNT            PIC S9(9) COMP.
           05  PERH-STATUS-CODE           PIC X(3).
           05  PERH-TREATY-REF            PIC X(12).
           05  PERH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERH-CURRENCY-CODE         PIC X(3).
           05  PERH-CONTACT-EMAIL         PIC X(80).
           05  PERH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERH-CANCELLED-FLAG        PIC X.
           05  PERH-VESSEL-NAME           PIC X(40).
           05  PERH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERH-FILLER          PIC X(23).
