<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-hold-search: broker hold after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Hold" />
</jsp:include>
<div class="qnm-page qnm-broker-hold">
  <h1>Broker Hold</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Hold no</th>
      <th>Broker ref</th>
      <th>Tax amount</th>
      <th>Voyage ref</th>
      <th>Gross amount</th>
      <th>Country code</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerHoldList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.holdNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${brokerHold.statusCode == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerHold.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerHold.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-hold.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerHold.grossAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerHold.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerHold.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-hold.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${brokerHold.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-hold.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(brokerHold.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerHold.statusCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerHold.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerHold.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-hold.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(brokerHold.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerHold.taxAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerHold.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerHold.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-hold.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${brokerHold.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-hold.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerHold.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-hold.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerHold.countryCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerHold.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerHold.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-hold.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(brokerHold.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
