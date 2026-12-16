<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-policy-detail: hull policy once the treaty year rolls over --%>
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
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullPolicy.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${hullPolicy.reserveAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPolicy.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullPolicy.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-policy.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullPolicy.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-policy.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullPolicy.sumInsured == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPolicy.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(hullPolicy.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${hullPolicy.reserveAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPolicy.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullPolicy.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-policy.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(hullPolicy.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${hullPolicy.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-policy.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(hullPolicy.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${hullPolicy.policyNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPolicy.policyNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullPolicy.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-policy.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(hullPolicy.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${hullPolicy.updatedTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPolicy.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullPolicy.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-policy.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${hullPolicy.hullRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-policy.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullPolicy.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-policy.approved-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullPolicy.lienFlag == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPolicy.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullPolicy.policyNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPolicy.policyNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullPolicy.voyageRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullPolicy.voyageRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
