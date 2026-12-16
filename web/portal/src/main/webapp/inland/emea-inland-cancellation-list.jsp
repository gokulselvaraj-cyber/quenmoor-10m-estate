<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-inland-cancellation-list: emea inland cancellation before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Inland Cancellation" />
</jsp:include>
<div class="qnm-page qnm-emea-inland-cancellation">
  <h1>Emea Inland Cancellation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cancellation no</th>
      <th>Inland ref</th>
      <th>Net amount</th>
      <th>Rate pct</th>
      <th>Updated ts</th>
      <th>Lien flag</th>
      <th>Settlement date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaInlandCancellationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cancellationNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaInlandCancellation.inlandRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-cancellation.inland-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandCancellation.lienFlag == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandCancellation.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandCancellation.cancellationNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-cancellation.cancellation-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandCancellation.settlementDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandCancellation.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaInlandCancellation.perilCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandCancellation.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(emeaInlandCancellation.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaInlandCancellation.updatedTs == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandCancellation.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandCancellation.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-cancellation.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(emeaInlandCancellation.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${emeaInlandCancellation.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-cancellation.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandCancellation.updatedTs == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandCancellation.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaInlandCancellation.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${emeaInlandCancellation.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-cancellation.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandCancellation.priority == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandCancellation.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandCancellation.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-cancellation.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandCancellation.cancellationNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandCancellation.cancellationNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaInlandCancellation.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(emeaInlandCancellation.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
