<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-cancellation-search: inland cancellation for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Cancellation" />
</jsp:include>
<div class="qnm-page qnm-inland-cancellation">
  <h1>Inland Cancellation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cancellation no</th>
      <th>Inland ref</th>
      <th>Created ts</th>
      <th>Insured name</th>
      <th>Line count</th>
      <th>Rate pct</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandCancellationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cancellationNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandCancellation.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-cancellation.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCancellation.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-cancellation.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCancellation.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-cancellation.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCancellation.effectiveDate == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCancellation.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(inlandCancellation.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${inlandCancellation.inlandRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-cancellation.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCancellation.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-cancellation.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCancellation.cancellationNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-cancellation.cancellation-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCancellation.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-cancellation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(inlandCancellation.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(inlandCancellation.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${inlandCancellation.inlandRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-cancellation.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCancellation.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-cancellation.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCancellation.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-cancellation.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCancellation.cancellationNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-cancellation.cancellation-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(inlandCancellation.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${inlandCancellation.cancellationNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-cancellation.cancellation-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCancellation.cancellationNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-cancellation.cancellation-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(inlandCancellation.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${inlandCancellation.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-cancellation.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancellationNo">Cancellation no</label>
    <input type="text" id="cancellationNo" name="cancellationNo" value="${fn:escapeXml(inlandCancellation.cancellationNo)}" />
    <span class="hint"><fmt:message key="hint.cancellation-no" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandCancellation.lineCount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCancellation.lineCount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
