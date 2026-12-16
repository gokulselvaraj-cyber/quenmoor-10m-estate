<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-retrocession-detail: broker retrocession for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Retrocession" />
</jsp:include>
<div class="qnm-page qnm-broker-retrocession">
  <h1>Broker Retrocession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Retrocession no</th>
      <th>Broker ref</th>
      <th>Surveyor ref</th>
      <th>Sum insured</th>
      <th>Contact email</th>
      <th>Peril code</th>
      <th>Status code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerRetrocessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.retrocessionNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerRetrocession.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-retrocession.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRetrocession.statusCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerRetrocession.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-retrocession.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRetrocession.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-retrocession.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRetrocession.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-retrocession.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRetrocession.portOfLoading == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerRetrocession.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-retrocession.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(brokerRetrocession.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(brokerRetrocession.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${brokerRetrocession.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-retrocession.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${brokerRetrocession.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-retrocession.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerRetrocession.retrocessionNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerRetrocession.retrocessionNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(brokerRetrocession.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(brokerRetrocession.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
