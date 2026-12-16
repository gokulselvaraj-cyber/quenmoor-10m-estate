      * ==================================================================
      * COPYBOOK : LIMT009Q - TRANSIT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMT009Q.
           05  LIMT-REC-TYPE        PIC X(2).
           05  LIMT-LIMIT-NO              PIC X(12).
           05  LIMT-TRANSIT-REF           PIC X(16).
           05  LIMT-SETTLEMENT-DATE       PIC 9(8).
           05  LIMT-SETTLEMENT-DATE-R REDEFINES LIMT-SETTLEMENT-DATE.
               10  LIMT-YYYY  PIC 9(4).
               10  LIMT-MM    PIC 99.
               10  LIMT-DD    PIC 99.
           05  LIMT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMT-TREATY-REF            PIC X(12).
           05  LIMT-QUANTITY              PIC S9(9) COMP.
           05  LIMT-INSURED-NAME          PIC X(60).
           05  LIMT-SURVEYOR-REF          PIC X(12).
           05  LIMT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMT-APPROVED-FLAG         PIC X.
           05  LIMT-VOYAGE-REF            PIC X(16).
           05  LIMT-STATUS-CODE           PIC X(3).
           05  LIMT-CONTACT-EMAIL         PIC X(80).
           05  LIMT-FILLER          PIC X(30).
