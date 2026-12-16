<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-accumulation-list: broker accumulation for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Accumulation" />
</jsp:include>
<div class="qnm-page qnm-broker-accumulation">
  <h1>Broker Accumulation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Accumulation no</th>
      <th>Broker ref</th>
      <th>Container count</th>
      <th>Deductible amount</th>
      <th>Cargo class</th>
      <th>Status code</th>
      <th>Settlement date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerAccumulationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.accumulationNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${brokerAccumulation.cargoClass == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAccumulation.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerAccumulation.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-accumulation.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${brokerAccumulation.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-accumulation.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${brokerAccumulation.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-accumulation.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${brokerAccumulation.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-accumulation.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerAccumulation.containerCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAccumulation.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerAccumulation.accumulationNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-accumulation.accumulation-no.notice" />
    </div>
  </c:if>
  <c:if test="${brokerAccumulation.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-accumulation.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(brokerAccumulation.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(brokerAccumulation.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${brokerAccumulation.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-accumulation.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(brokerAccumulation.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerAccumulation.deductibleAmount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAccumulation.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerAccumulation.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-accumulation.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerAccumulation.statusCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAccumulation.statusCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
