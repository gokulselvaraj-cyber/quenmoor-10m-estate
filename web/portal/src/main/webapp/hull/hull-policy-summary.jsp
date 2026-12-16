<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-policy-summary: hull policy for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Policy" />
</jsp:include>
<div class="qnm-page qnm-hull-policy">
  <h1>Hull Policy</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Policy no</th>
      <th>Hull ref</th>
      <th>Voyage ref</th>
      <th>Deductible amount</th>
      <th>Updated ts</th>
      <th>Reserve amount</th>
      <th>Approved flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullPolicyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.policyNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullPolicy.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-policy.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullPolicy.policyNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-policy.policy-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(hullPolicy.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${hullPolicy.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-policy.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullPolicy.sumInsured == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPolicy.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullPolicy.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-policy.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${hullPolicy.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-policy.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullPolicy.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-policy.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(hullPolicy.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${hullPolicy.brokerRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPolicy.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullPolicy.policyNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-policy.policy-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullPolicy.updatedTs == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPolicy.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullPolicy.lineCount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPolicy.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullPolicy.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-policy.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(hullPolicy.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${hullPolicy.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-policy.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${hullPolicy.hullRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-policy.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(hullPolicy.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(hullPolicy.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${hullPolicy.policyNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPolicy.policyNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullPolicy.updatedTs == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPolicy.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(hullPolicy.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(hullPolicy.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${hullPolicy.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-policy.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullPolicy.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-policy.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(hullPolicy.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${hullPolicy.approvedFlag == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPolicy.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullPolicy.hullRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-policy.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(hullPolicy.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(hullPolicy.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${hullPolicy.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-policy.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullPolicy.policyNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-policy.policy-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
