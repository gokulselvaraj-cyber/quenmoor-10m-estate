      * ==================================================================
      * COPYBOOK : LIMT01XQ - AMER TRANSIT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMT01XQ.
           05  LIMT-REC-TYPE        PIC X(2).
           05  LIMT-LIMIT-NO              PIC X(12).
           05  LIMT-TRANSIT-REF           PIC X(16).
           05  LIMT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMT-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMT-CANCELLED-FLAG        PIC X.
           05  LIMT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMT-COUNTRY-CODE          PIC X(2).
           05  LIMT-SURVEYOR-REF          PIC X(12).
           05  LIMT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMT-FILLER          PIC X(30).
