<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-settlement-search: inland settlement ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Settlement" />
</jsp:include>
<div class="qnm-page qnm-inland-settlement">
  <h1>Inland Settlement</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Settlement no</th>
      <th>Inland ref</th>
      <th>Cancelled flag</th>
      <th>Lien flag</th>
      <th>Effective date</th>
      <th>Created by</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandSettlementList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.settlementNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(inlandSettlement.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandSettlement.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementNo">Settlement no</label>
    <input type="text" id="settlementNo" name="settlementNo" value="${fn:escapeXml(inlandSettlement.settlementNo)}" />
    <span class="hint"><fmt:message key="hint.settlement-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(inlandSettlement.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandSettlement.effectiveDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSettlement.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandSettlement.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-settlement.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandSettlement.createdBy == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSettlement.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandSettlement.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-settlement.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandSettlement.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-settlement.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandSettlement.voyageRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSettlement.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandSettlement.lienFlag == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSettlement.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(inlandSettlement.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(inlandSettlement.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandSettlement.brokerRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSettlement.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(inlandSettlement.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandSettlement.inlandRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandSettlement.inlandRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
