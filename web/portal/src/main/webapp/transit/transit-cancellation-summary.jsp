<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-cancellation-summary: transit cancellation for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Cancellation" />
</jsp:include>
<div class="qnm-page qnm-transit-cancellation">
  <h1>Transit Cancellation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cancellation no</th>
      <th>Transit ref</th>
      <th>Insured name</th>
      <th>Reserve amount</th>
      <th>Settlement date</th>
      <th>Port of loading</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitCancellationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cancellationNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(transitCancellation.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${transitCancellation.portOfLoading == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCancellation.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(transitCancellation.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${transitCancellation.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-cancellation.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancellationNo">Cancellation no</label>
    <input type="text" id="cancellationNo" name="cancellationNo" value="${fn:escapeXml(transitCancellation.cancellationNo)}" />
    <span class="hint"><fmt:message key="hint.cancellation-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancellationNo">Cancellation no</label>
    <input type="text" id="cancellationNo" name="cancellationNo" value="${fn:escapeXml(transitCancellation.cancellationNo)}" />
    <span class="hint"><fmt:message key="hint.cancellation-no" /></span>
  </div>
  <c:if test="${transitCancellation.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-cancellation.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(transitCancellation.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${transitCancellation.portOfLoading == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCancellation.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitCancellation.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-cancellation.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitCancellation.containerCount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCancellation.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(transitCancellation.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${transitCancellation.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-cancellation.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(transitCancellation.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${transitCancellation.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-cancellation.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${transitCancellation.transitRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-cancellation.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitCancellation.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-cancellation.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(transitCancellation.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${transitCancellation.cancellationNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-cancellation.cancellation-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
