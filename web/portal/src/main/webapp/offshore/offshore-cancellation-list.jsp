<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-cancellation-list: offshore cancellation for the claims handler queue --%>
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
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(offshoreCancellation.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${offshoreCancellation.cancellationNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-cancellation.cancellation-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCancellation.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-cancellation.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCancellation.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-cancellation.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCancellation.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-cancellation.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCancellation.priority == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCancellation.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreCancellation.perilCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCancellation.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCancellation.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-cancellation.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCancellation.statusCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCancellation.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreCancellation.cancellationNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-cancellation.cancellation-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreCancellation.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-cancellation.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(offshoreCancellation.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(offshoreCancellation.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${offshoreCancellation.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-cancellation.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreCancellation.priority == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCancellation.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreCancellation.cancellationNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreCancellation.cancellationNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
