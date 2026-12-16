<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-retrocession-detail: marine retrocession for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Retrocession" />
</jsp:include>
<div class="qnm-page qnm-marine-retrocession">
  <h1>Marine Retrocession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Retrocession no</th>
      <th>Marine ref</th>
      <th>Treaty ref</th>
      <th>Insured name</th>
      <th>Lien flag</th>
      <th>Settlement date</th>
      <th>Country code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineRetrocessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.retrocessionNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.countryCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineRetrocession.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-retrocession.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-retrocession.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineRetrocession.settlementDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineRetrocession.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineRetrocession.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-retrocession.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(marineRetrocession.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="retrocessionNo">Retrocession no</label>
    <input type="text" id="retrocessionNo" name="retrocessionNo" value="${fn:escapeXml(marineRetrocession.retrocessionNo)}" />
    <span class="hint"><fmt:message key="hint.retrocession-no" /></span>
  </div>
  <c:choose>
    <c:when test="${marineRetrocession.settlementDate == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineRetrocession.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(marineRetrocession.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${marineRetrocession.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-retrocession.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-retrocession.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-retrocession.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineRetrocession.netAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineRetrocession.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineRetrocession.settlementDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineRetrocession.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(marineRetrocession.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="retrocessionNo">Retrocession no</label>
    <input type="text" id="retrocessionNo" name="retrocessionNo" value="${fn:escapeXml(marineRetrocession.retrocessionNo)}" />
    <span class="hint"><fmt:message key="hint.retrocession-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(marineRetrocession.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${marineRetrocession.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-retrocession.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.remarks gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-retrocession.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${marineRetrocession.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-retrocession.settlement-date.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
