      * ==================================================================
      * COPYBOOK : STAL074L - NORDIC1LIABILITY STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAL074L.
           05  STAL-REC-TYPE        PIC X(2).
           05  STAL-STATEMENT-NO          PIC X(12).
           05  STAL-LIABILITY-REF         PIC X(10).
           05  STAL-STATUS-CODE           PIC X(3).
           05  STAL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAL-EFFECTIVE-DATE        PIC 9(8).
           05  STAL-EFFECTIVE-DATE-R REDEFINES STAL-EFFECTIVE-DATE.
               10  STAL-YYYY  PIC 9(4).
               10  STAL-MM    PIC 99.
               10  STAL-DD    PIC 99.
           05  STAL-BROKER-REF            PIC X(14).
           05  STAL-VOYAGE-REF            PIC X(16).
           05  STAL-PERIL-CODE            PIC X(4).
           05  STAL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAL-CONTACT-EMAIL         PIC X(80).
           05  STAL-CARGO-CLASS           PIC X(4).
           05  STAL-FILLER          PIC X(37).
