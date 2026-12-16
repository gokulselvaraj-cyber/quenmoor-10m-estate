      * ==================================================================
      * COPYBOOK : DOCI005O - INLAND DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCI005O.
           05  DOCI-REC-TYPE        PIC X(2).
           05  DOCI-DOCUMENT-NO           PIC X(12).
           05  DOCI-INLAND-REF            PIC X(10).
           05  DOCI-VOYAGE-REF            PIC X(16).
           05  DOCI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCI-LIEN-FLAG             PIC X.
           05  DOCI-SURVEYOR-REF          PIC X(12).
           05  DOCI-VESSEL-NAME           PIC X(40).
           05  DOCI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCI-BROKER-REF            PIC X(14).
           05  DOCI-PRIORITY              PIC S9(9) COMP.
           05  DOCI-UPDATED-TS            PIC X(26).
           05  DOCI-FILLER          PIC X(28).
