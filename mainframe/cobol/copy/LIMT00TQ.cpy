      * ==================================================================
      * COPYBOOK : LIMT00TQ - EMEA TRANSIT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMT00TQ.
           05  LIMT-REC-TYPE        PIC X(2).
           05  LIMT-LIMIT-NO              PIC X(12).
           05  LIMT-TRANSIT-REF           PIC X(10).
           05  LIMT-EFFECTIVE-DATE        PIC 9(8).
           05  LIMT-EFFECTIVE-DATE-R REDEFINES LIMT-EFFECTIVE-DATE.
               10  LIMT-YYYY  PIC 9(4).
               10  LIMT-MM    PIC 99.
               10  LIMT-DD    PIC 99.
           05  LIMT-SURVEYOR-REF          PIC X(12).
           05  LIMT-STATUS-CODE           PIC X(3).
           05  LIMT-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMT-QUANTITY              PIC S9(9) COMP.
           05  LIMT-FILLER          PIC X(30).
