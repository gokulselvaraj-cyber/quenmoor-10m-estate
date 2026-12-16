<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-certificate-edit: storage certificate once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Certificate" />
</jsp:include>
<div class="qnm-page qnm-storage-certificate">
  <h1>Storage Certificate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Certificate no</th>
      <th>Storage ref</th>
      <th>Contact email</th>
      <th>Sum insured</th>
      <th>Cancelled flag</th>
      <th>Port of discharge</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageCertificateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.certificateNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${storageCertificate.portOfDischarge == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCertificate.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCertificate.storageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-certificate.storage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCertificate.certificateNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCertificate.certificateNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageCertificate.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCertificate.sumInsured == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCertificate.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCertificate.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-certificate.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(storageCertificate.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(storageCertificate.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${storageCertificate.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-certificate.settlement-date.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
