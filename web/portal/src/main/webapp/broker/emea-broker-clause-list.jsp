<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-broker-clause-list: emea broker clause when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Broker Clause" />
</jsp:include>
<div class="qnm-page qnm-emea-broker-clause">
  <h1>Emea Broker Clause</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Clause no</th>
      <th>Broker ref</th>
      <th>Expiry date</th>
      <th>Status code</th>
      <th>Created by</th>
      <th>Gross weight kg</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaBrokerClauseList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.clauseNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaBrokerClause.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-clause.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerClause.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-clause.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(emeaBrokerClause.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${emeaBrokerClause.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-clause.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerClause.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-clause.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(emeaBrokerClause.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaBrokerClause.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaBrokerClause.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaBrokerClause.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${emeaBrokerClause.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-clause.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(emeaBrokerClause.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaBrokerClause.expiryDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerClause.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerClause.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-clause.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerClause.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-clause.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaBrokerClause.statusCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerClause.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerClause.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-clause.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerClause.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-clause.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaBrokerClause.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${emeaBrokerClause.clauseNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-clause.clause-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaBrokerClause.treatyRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerClause.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaBrokerClause.brokerRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerClause.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerClause.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-clause.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaBrokerClause.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${emeaBrokerClause.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-clause.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaBrokerClause.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${emeaBrokerClause.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-clause.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerClause.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-clause.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerClause.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-clause.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerClause.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-clause.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerClause.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-clause.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerClause.treatyRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-clause.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="clauseNo">Clause no</label>
    <input type="text" id="clauseNo" name="clauseNo" value="${fn:escapeXml(emeaBrokerClause.clauseNo)}" />
    <span class="hint"><fmt:message key="hint.clause-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(emeaBrokerClause.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${emeaBrokerClause.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-clause.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerClause.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-clause.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaBrokerClause.treatyRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerClause.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(emeaBrokerClause.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaBrokerClause.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${emeaBrokerClause.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-clause.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(emeaBrokerClause.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${emeaBrokerClause.clauseNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-clause.clause-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
