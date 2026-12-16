<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- storage-currency-summary: storage currency before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Storage Currency" />
</jsp:include>
<div class="qnm-page qnm-storage-currency">
  <h1>Storage Currency</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Currency no</th>
      <th>Storage ref</th>
      <th>Priority</th>
      <th>Status code</th>
      <th>Contact email</th>
      <th>Created ts</th>
      <th>Surveyor ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${storageCurrencyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.currencyNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(storageCurrency.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCurrency.voyageRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCurrency.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(storageCurrency.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCurrency.settlementDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCurrency.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCurrency.cancelledFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCurrency.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCurrency.statusCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCurrency.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCurrency.currencyNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="storage-currency.currency-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageCurrency.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${storageCurrency.storageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-currency.storage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(storageCurrency.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyNo">Currency no</label>
    <input type="text" id="currencyNo" name="currencyNo" value="${fn:escapeXml(storageCurrency.currencyNo)}" />
    <span class="hint"><fmt:message key="hint.currency-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(storageCurrency.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCurrency.surveyorRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCurrency.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${storageCurrency.surveyorRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCurrency.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(storageCurrency.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageCurrency.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <c:if test="${storageCurrency.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-currency.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(storageCurrency.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(storageCurrency.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${storageCurrency.currencyNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-currency.currency-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(storageCurrency.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(storageCurrency.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(storageCurrency.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${storageCurrency.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-currency.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(storageCurrency.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyNo">Currency no</label>
    <input type="text" id="currencyNo" name="currencyNo" value="${fn:escapeXml(storageCurrency.currencyNo)}" />
    <span class="hint"><fmt:message key="hint.currency-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(storageCurrency.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(storageCurrency.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCurrency.cancelledFlag == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCurrency.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(storageCurrency.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="storageRef">Storage ref</label>
    <input type="text" id="storageRef" name="storageRef" value="${fn:escapeXml(storageCurrency.storageRef)}" />
    <span class="hint"><fmt:message key="hint.storage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(storageCurrency.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${storageCurrency.settlementDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCurrency.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${storageCurrency.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="storage-currency.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${storageCurrency.settlementDate == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${storageCurrency.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(storageCurrency.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${storageCurrency.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="storage-currency.status-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
