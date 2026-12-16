      * ==================================================================
      * COPYBOOK : DOCI03HO - GULF INLAND DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCI03HO.
           05  DOCI-REC-TYPE        PIC X(2).
           05  DOCI-DOCUMENT-NO           PIC X(12).
           05  DOCI-INLAND-REF            PIC X(16).
           05  DOCI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCI-BROKER-REF            PIC X(14).
           05  DOCI-STATUS-CODE           PIC X(3).
           05  DOCI-CANCELLED-FLAG        PIC X.
           05  DOCI-TREATY-REF            PIC X(12).
           05  DOCI-EFFECTIVE-DATE        PIC 9(8).
           05  DOCI-EFFECTIVE-DATE-R REDEFINES DOCI-EFFECTIVE-DATE.
               10  DOCI-YYYY  PIC 9(4).
               10  DOCI-MM    PIC 99.
               10  DOCI-DD    PIC 99.
           05  DOCI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCI-FILLER          PIC X(28).
