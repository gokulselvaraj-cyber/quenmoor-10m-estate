      * ==================================================================
      * COPYBOOK : COMM00DU - MARINE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMM00DU.
           05  COMM-REC-TYPE        PIC X(2).
           05  COMM-COMMISSION-NO         PIC X(12).
           05  COMM-MARINE-REF            PIC X(10).
           05  COMM-PORT-OF-DISCHARGE     PIC X(5).
           05  COMM-STATUS-CODE           PIC X(3).
           05  COMM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMM-REMARKS               PIC X(120).
           05  COMM-LIEN-FLAG             PIC X.
           05  COMM-CONTACT-EMAIL         PIC X(80).
           05  COMM-COUNTRY-CODE          PIC X(2).
           05  COMM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMM-FILLER          PIC X(34).
