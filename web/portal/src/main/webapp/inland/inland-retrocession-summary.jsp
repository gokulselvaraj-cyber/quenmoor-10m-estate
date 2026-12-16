<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-retrocession-summary: inland retrocession for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Retrocession" />
</jsp:include>
<div class="qnm-page qnm-inland-retrocession">
  <h1>Inland Retrocession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Retrocession no</th>
      <th>Inland ref</th>
      <th>Settlement date</th>
      <th>Port of discharge</th>
      <th>Contact email</th>
      <th>Port of loading</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandRetrocessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.retrocessionNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${inlandRetrocession.portOfLoading == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRetrocession.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRetrocession.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-retrocession.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRetrocession.inlandRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-retrocession.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRetrocession.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-retrocession.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandRetrocession.inlandRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRetrocession.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRetrocession.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-retrocession.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandRetrocession.vesselName == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRetrocession.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandRetrocession.vesselName == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRetrocession.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandRetrocession.retrocessionNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandRetrocession.retrocessionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandRetrocession.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-retrocession.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(inlandRetrocession.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <div class="qnm-field">
    <label for="retrocessionNo">Retrocession no</label>
    <input type="text" id="retrocessionNo" name="retrocessionNo" value="${fn:escapeXml(inlandRetrocession.retrocessionNo)}" />
    <span class="hint"><fmt:message key="hint.retrocession-no" /></span>
  </div>
  <c:if test="${inlandRetrocession.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-retrocession.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${inlandRetrocession.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-retrocession.vessel-name.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
