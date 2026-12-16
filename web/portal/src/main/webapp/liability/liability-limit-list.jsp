<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-limit-list: liability limit for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Limit" />
</jsp:include>
<div class="qnm-page qnm-liability-limit">
  <h1>Liability Limit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Limit no</th>
      <th>Liability ref</th>
      <th>Cargo class</th>
      <th>Country code</th>
      <th>Voyage ref</th>
      <th>Currency code</th>
      <th>Sum insured</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityLimitList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.limitNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityLimit.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-limit.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(liabilityLimit.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${liabilityLimit.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-limit.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityLimit.portOfLoading == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLimit.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityLimit.currencyCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLimit.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityLimit.countryCode == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLimit.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityLimit.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLimit.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityLimit.portOfDischarge == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityLimit.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityLimit.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-limit.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(liabilityLimit.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
