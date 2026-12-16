<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-premium-list: broker premium when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Premium" />
</jsp:include>
<div class="qnm-page qnm-broker-premium">
  <h1>Broker Premium</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Premium no</th>
      <th>Broker ref</th>
      <th>Peril code</th>
      <th>Created by</th>
      <th>Priority</th>
      <th>Insured name</th>
      <th>Cargo class</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerPremiumList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.premiumNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerPremium.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-premium.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPremium.lienFlag == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPremium.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(brokerPremium.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerPremium.brokerRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPremium.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(brokerPremium.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${brokerPremium.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-premium.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPremium.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-premium.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(brokerPremium.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${brokerPremium.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-premium.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(brokerPremium.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(brokerPremium.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${brokerPremium.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-premium.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerPremium.sumInsured == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerPremium.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerPremium.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-premium.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${brokerPremium.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-premium.approved-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
