<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-storage-certificate-list: emea storage certificate when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Storage Certificate" />
</jsp:include>
<div class="qnm-page qnm-emea-storage-certificate">
  <h1>Emea Storage Certificate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Certificate no</th>
      <th>Storage ref</th>
      <th>Reserve amount</th>
      <th>Rate pct</th>
      <th>Approved flag</th>
      <th>Quantity</th>
      <th>Vessel name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaStorageCertificateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.certificateNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaStorageCertificate.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-certificate.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCertificate.certificateNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-certificate.certificate-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCertificate.storageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-certificate.storage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCertificate.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-certificate.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCertificate.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-certificate.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCertificate.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-certificate.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageCertificate.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-certificate.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaStorageCertificate.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaStorageCertificate.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageCertificate.certificateNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageCertificate.certificateNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
