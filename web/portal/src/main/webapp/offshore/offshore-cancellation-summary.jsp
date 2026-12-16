<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-cancellation-summary: offshore cancellation for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Cancellation" />
</jsp:include>
<div class="qnm-page qnm-offshore-cancellation">
  <h1>Offshore Cancellation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cancellation no</th>
      <th>Offshore ref</th>
      <th>Port of discharge</th>
      <th>Peril code</th>
      <th>Priority</th>
      <th>Approved flag</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreCancellationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cancellationNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreCancellation.cancellationNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-cancellation.cancellation-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(offshoreCancellation.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${offshoreCancellation.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-cancellation.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCancellation.contactEmail == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCancellation.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreCancellation.insuredName == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCancellation.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreCancellation.cancellationNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCancellation.cancellationNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreCancellation.portOfDischarge == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCancellation.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCancellation.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-cancellation.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(offshoreCancellation.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(offshoreCancellation.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(offshoreCancellation.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${offshoreCancellation.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-cancellation.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(offshoreCancellation.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
