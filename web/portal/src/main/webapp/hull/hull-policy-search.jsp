<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-policy-search: hull policy before it reaches the ledger --%>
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
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(hullPolicy.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${hullPolicy.policyNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-policy.policy-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullPolicy.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-policy.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${hullPolicy.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-policy.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullPolicy.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-policy.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullPolicy.updatedTs gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-policy.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullPolicy.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-policy.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullPolicy.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-policy.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullPolicy.voyageRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-policy.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullPolicy.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-policy.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullPolicy.hullRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPolicy.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullPolicy.updatedTs == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPolicy.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(hullPolicy.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${hullPolicy.policyNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-policy.policy-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
