<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-bordereau-detail: inland bordereau for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Bordereau" />
</jsp:include>
<div class="qnm-page qnm-inland-bordereau">
  <h1>Inland Bordereau</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Bordereau no</th>
      <th>Inland ref</th>
      <th>Gross amount</th>
      <th>Created ts</th>
      <th>Sum insured</th>
      <th>Voyage ref</th>
      <th>Reserve amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandBordereauList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.bordereauNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(inlandBordereau.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(inlandBordereau.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandBordereau.countryCode == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandBordereau.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(inlandBordereau.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${inlandBordereau.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-bordereau.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandBordereau.bordereauNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandBordereau.bordereauNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandBordereau.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-bordereau.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandBordereau.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandBordereau.settlementDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandBordereau.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandBordereau.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-bordereau.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandBordereau.updatedTs == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandBordereau.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(inlandBordereau.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${inlandBordereau.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-bordereau.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandBordereau.bordereauNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-bordereau.bordereau-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandBordereau.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-bordereau.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandBordereau.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-bordereau.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${inlandBordereau.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-bordereau.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="bordereauNo">Bordereau no</label>
    <input type="text" id="bordereauNo" name="bordereauNo" value="${fn:escapeXml(inlandBordereau.bordereauNo)}" />
    <span class="hint"><fmt:message key="hint.bordereau-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(inlandBordereau.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(inlandBordereau.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(inlandBordereau.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandBordereau.taxAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandBordereau.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandBordereau.taxAmount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandBordereau.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandBordereau.inlandRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-bordereau.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandBordereau.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-bordereau.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(inlandBordereau.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
