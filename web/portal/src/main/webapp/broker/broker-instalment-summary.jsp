<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-instalment-summary: broker instalment once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Instalment" />
</jsp:include>
<div class="qnm-page qnm-broker-instalment">
  <h1>Broker Instalment</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Instalment no</th>
      <th>Broker ref</th>
      <th>Quantity</th>
      <th>Updated ts</th>
      <th>Gross amount</th>
      <th>Currency code</th>
      <th>Created ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerInstalmentList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.instalmentNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerInstalment.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-instalment.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerInstalment.updatedTs == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInstalment.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerInstalment.voyageRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInstalment.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerInstalment.grossAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInstalment.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerInstalment.instalmentNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-instalment.instalment-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInstalment.instalmentNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-instalment.instalment-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInstalment.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-instalment.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInstalment.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-instalment.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(brokerInstalment.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(brokerInstalment.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(brokerInstalment.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${brokerInstalment.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-instalment.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInstalment.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-instalment.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInstalment.quantity gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-instalment.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInstalment.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-instalment.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInstalment.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-instalment.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${brokerInstalment.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-instalment.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(brokerInstalment.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(brokerInstalment.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(brokerInstalment.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(brokerInstalment.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerInstalment.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(brokerInstalment.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInstalment.currencyCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInstalment.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerInstalment.quantity == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInstalment.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${brokerInstalment.grossAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInstalment.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(brokerInstalment.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerInstalment.lineCount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerInstalment.lineCount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
