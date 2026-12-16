<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-document-list: marine document when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Document" />
</jsp:include>
<div class="qnm-page qnm-marine-document">
  <h1>Marine Document</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Document no</th>
      <th>Marine ref</th>
      <th>Contact email</th>
      <th>Gross weight kg</th>
      <th>Cargo class</th>
      <th>Gross amount</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineDocumentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.documentNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(marineDocument.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${marineDocument.contactEmail == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDocument.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineDocument.approvedFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDocument.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineDocument.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-document.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(marineDocument.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:choose>
    <c:when test="${marineDocument.documentNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDocument.documentNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineDocument.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-document.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${marineDocument.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-document.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${marineDocument.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-document.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${marineDocument.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-document.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${marineDocument.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-document.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineDocument.marineRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDocument.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineDocument.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-document.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(marineDocument.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${marineDocument.approvedFlag == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDocument.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineDocument.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-document.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(marineDocument.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${marineDocument.countryCode == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDocument.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(marineDocument.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${marineDocument.cargoClass == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDocument.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineDocument.marineRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-document.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineDocument.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-document.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineDocument.cargoClass == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDocument.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineDocument.countryCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDocument.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(marineDocument.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${marineDocument.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-document.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${marineDocument.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-document.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(marineDocument.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${marineDocument.containerCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDocument.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineDocument.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-document.gross-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
