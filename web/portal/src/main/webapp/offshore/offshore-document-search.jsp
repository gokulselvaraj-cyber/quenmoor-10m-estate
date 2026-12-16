<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-document-search: offshore document ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Document" />
</jsp:include>
<div class="qnm-page qnm-offshore-document">
  <h1>Offshore Document</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Document no</th>
      <th>Offshore ref</th>
      <th>Line count</th>
      <th>Reserve amount</th>
      <th>Tax amount</th>
      <th>Cancelled flag</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreDocumentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.documentNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${offshoreDocument.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-document.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreDocument.createdTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreDocument.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreDocument.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-document.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreDocument.createdBy == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreDocument.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreDocument.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-document.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreDocument.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-document.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreDocument.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-document.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreDocument.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-document.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreDocument.documentNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-document.document-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(offshoreDocument.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(offshoreDocument.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${offshoreDocument.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-document.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreDocument.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-document.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreDocument.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-document.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(offshoreDocument.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${offshoreDocument.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-document.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(offshoreDocument.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${offshoreDocument.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-document.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(offshoreDocument.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(offshoreDocument.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(offshoreDocument.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreDocument.settlementDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreDocument.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreDocument.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-document.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreDocument.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <c:if test="${offshoreDocument.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-document.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreDocument.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-document.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreDocument.documentNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreDocument.documentNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(offshoreDocument.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${offshoreDocument.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-document.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreDocument.lineCount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreDocument.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreDocument.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-document.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreDocument.createdBy == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreDocument.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreDocument.reserveAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreDocument.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreDocument.cancelledFlag == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreDocument.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="offshoreRef">Offshore ref</label>
    <input type="text" id="offshoreRef" name="offshoreRef" value="${fn:escapeXml(offshoreDocument.offshoreRef)}" />
    <span class="hint"><fmt:message key="hint.offshore-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(offshoreDocument.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(offshoreDocument.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(offshoreDocument.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
