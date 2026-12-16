<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-voyage-summary: liability voyage ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Voyage" />
</jsp:include>
<div class="qnm-page qnm-liability-voyage">
  <h1>Liability Voyage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Voyage no</th>
      <th>Liability ref</th>
      <th>Created by</th>
      <th>Container count</th>
      <th>Line count</th>
      <th>Deductible amount</th>
      <th>Currency code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityVoyageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.voyageNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(liabilityVoyage.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityVoyage.brokerRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityVoyage.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityVoyage.voyageNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityVoyage.voyageNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(liabilityVoyage.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityVoyage.containerCount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityVoyage.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(liabilityVoyage.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(liabilityVoyage.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${liabilityVoyage.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-voyage.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityVoyage.lineCount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityVoyage.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityVoyage.containerCount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityVoyage.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityVoyage.settlementDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityVoyage.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityVoyage.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-voyage.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityVoyage.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-voyage.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityVoyage.currencyCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityVoyage.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityVoyage.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-voyage.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityVoyage.containerCount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityVoyage.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(liabilityVoyage.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityVoyage.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityVoyage.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
